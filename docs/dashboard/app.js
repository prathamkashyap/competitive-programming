// Dashboard application
const PAGE_SIZE = 100;
const SUBMISSION_PLATFORMS = [
    'leetcode',
    'hackerrank',
    'codechef',
    'hackerearth',
    'geeksforgeeks',
    'codeforces',
];

let externalStats = null;
let allProblems = [];
let filteredProblems = [];
let visibleLimit = PAGE_SIZE;

// Load data on page load
document.addEventListener('DOMContentLoaded', async () => {
    await loadData();
    setupEventListeners();
});

function normalizeArchiveLanguage(rawLang) {
    const lang = (rawLang || '').toLowerCase();
    if (lang.includes('c++') || lang.startsWith('cpp')) return 'cpp';
    if (lang.includes('pyth') || lang.includes('pypy')) return 'python';
    if (lang.includes('java') && !lang.includes('javascript')) return 'java';
    if (lang === 'c' || lang.startsWith('gnu c')) return 'c';
    if (lang.includes('sql')) return 'sql';
    return 'other';
}

async function loadArchiveManifests() {
    const requests = SUBMISSION_PLATFORMS.map(async (platform) => {
        try {
            const resp = await fetch(`../../data/submissions/${platform}.json`);
            if (!resp.ok) return [];
            const manifest = await resp.json();
            const subs = Array.isArray(manifest.submissions) ? manifest.submissions : [];
            return subs.map((item) => ({
                platform: item.platform || platform,
                source: 'archive',
                code: item.problem_id || item.problem_slug || '-',
                title: item.problem_title || item.problem_slug || item.problem_id || '',
                rating: null,
                language: normalizeArchiveLanguage(item.language),
                rawLanguage: item.language || '',
                path: item.source_path || '',
                problemUrl: item.problem_url || null,
                submissionUrl: item.submission_url || null,
            }));
        } catch (_err) {
            return [];
        }
    });
    const groups = await Promise.all(requests);
    return groups.flat();
}

async function loadData() {
    try {
        const statsResponse = await fetch('../generated/external-stats.json');
        externalStats = await statsResponse.json();
        renderStats();

        const [problemsResponse, archiveEntries] = await Promise.all([
            fetch('../generated/problem-index.json'),
            loadArchiveManifests(),
        ]);
        const problemIndex = await problemsResponse.json();
        const curatedEntries = (problemIndex.problems || []).map((problem) => ({
            ...problem,
            source: 'curated',
            rawLanguage: problem.language || 'other',
            problemUrl: null,
            submissionUrl: null,
        }));

        allProblems = [...curatedEntries, ...archiveEntries];
        filteredProblems = allProblems;
        populateFilters();
        renderProblems();
    } catch (error) {
        console.error('Error loading data:', error);
        document.getElementById('stats-loading').textContent = 'Error loading statistics';
        document.getElementById('problems-loading').textContent = 'Error loading problems';
    }
}

function metricLines(stat) {
    const metrics = stat.metrics || {};
    const platform = (stat.platform || '').toLowerCase();
    const lines = [];

    if (platform === 'leetcode') {
        lines.push(`${metrics.solved || 0} solved`);
        lines.push(`${metrics.easy || 0}E / ${metrics.medium || 0}M / ${metrics.hard || 0}H`);
        if (metrics.streak_days) lines.push(`${metrics.streak_days} day streak`);
    } else if (platform === 'codeforces') {
        lines.push(`Rating: ${metrics.rating || 'N/A'} (${metrics.rank || 'N/A'})`);
        lines.push(`${metrics.solved || 0} solved`);
    } else if (platform === 'codechef') {
        lines.push(`Rating: ${metrics.rating || 'N/A'} (★${metrics.stars || 0})`);
        lines.push(`${metrics.solved || 0} solved`);
        if (metrics.league) lines.push(String(metrics.league));
    } else if (platform === 'hackerrank') {
        lines.push(`${metrics.total_stars || 0} stars`);
        lines.push(`${metrics.total_challenges_solved || 0} solved`);
    } else if (platform === 'hackerearth') {
        lines.push(`${metrics.points || 0} points`);
        lines.push(`${metrics.solved || 0} solved`);
    } else if (platform === 'geeksforgeeks') {
        lines.push(`Score: ${metrics.coding_score || 0}`);
        lines.push(`${metrics.solved || 0} solved`);
    } else if (Object.keys(metrics).length > 0) {
        lines.push(`${Object.keys(metrics).length} metrics available`);
    } else {
        lines.push('No metrics available');
    }

    return lines;
}

function appendText(parent, tag, className, text) {
    const element = document.createElement(tag);
    if (className) element.className = className;
    element.textContent = text;
    parent.appendChild(element);
    return element;
}

function renderStats() {
    const container = document.getElementById('stats-container');
    document.getElementById('stats-loading').style.display = 'none';
    container.replaceChildren();

    if (!externalStats || externalStats.length === 0) {
        appendText(container, 'p', '', 'No statistics available');
        return;
    }

    for (const stat of externalStats) {
        const card = document.createElement('div');
        card.className = 'stat-card';

        appendText(card, 'h3', '', stat.platform || 'Unknown platform');

        const badges = document.createElement('div');
        badges.className = 'stat-badges';
        const sourceBadge = appendText(
            badges,
            'span',
            'status-badge ' + ((stat.source_type || 'live') === 'live' ? 'status-live' : 'status-snapshot'),
            (stat.source_type || 'live') === 'live' ? 'Live retrieval' : 'Snapshot'
        );
        sourceBadge.title = 'Data source type';
        card.appendChild(badges);

        appendText(card, 'div', 'stat-detail', `Status: ${stat.status || 'unknown'}`);
        appendText(card, 'div', 'stat-detail', `Last verified: ${stat.retrieved_at || 'unknown'}`);
        appendText(card, 'div', 'stat-detail', `Method: ${stat.retrieval_method || stat.source || 'unknown'}`);

        for (const line of metricLines(stat)) {
            appendText(card, 'div', 'stat-detail', line);
        }

        container.appendChild(card);
    }
}

function ratingBadgeClass(rating) {
    if (rating < 1200) return 'rating-800-1200';
    if (rating < 1400) return 'rating-1200-1400';
    if (rating < 1600) return 'rating-1400-1600';
    if (rating < 1800) return 'rating-1600-1800';
    if (rating < 2000) return 'rating-1800-2000';
    return 'rating-2000';
}

function renderProblems() {
    const tbody = document.getElementById('problems-body');
    const pagination = document.getElementById('pagination-controls');
    document.getElementById('problems-loading').style.display = 'none';
    tbody.replaceChildren();
    pagination.replaceChildren();

    const visibleItems = filteredProblems.slice(0, visibleLimit);
    document.getElementById('results-count').textContent =
        `Showing ${visibleItems.length} of ${filteredProblems.length} matching entries (${allProblems.length} total)`;

    if (filteredProblems.length === 0) {
        const row = document.createElement('tr');
        const cell = appendText(row, 'td', 'empty-state', 'No problems match your filters');
        cell.colSpan = 7;
        tbody.appendChild(row);
        return;
    }

    for (const problem of visibleItems) {
        const row = document.createElement('tr');
        const platform = problem.platform || 'unknown';
        const source = problem.source || 'curated';
        const code = problem.code || '-';
        const title = problem.title || '';
        const rating = problem.rating || null;
        const language = problem.language || 'other';
        const path = problem.path || '';
        const githubUrl = `https://github.com/prathamkashyap/competitive-programming/blob/main/${path}`;

        const platformCell = document.createElement('td');
        appendText(platformCell, 'span', `platform-badge platform-${platform}`, platform);
        row.appendChild(platformCell);

        const sourceCell = document.createElement('td');
        appendText(
            sourceCell,
            'span',
            `source-badge source-${source}`,
            source === 'curated' ? 'Curated' : 'Archive'
        );
        row.appendChild(sourceCell);

        const codeCell = document.createElement('td');
        appendText(codeCell, 'code', '', code);
        row.appendChild(codeCell);

        const titleCell = document.createElement('td');
        if (title) {
            titleCell.textContent = title;
        } else {
            appendText(titleCell, 'em', 'muted-text', 'No title');
        }
        row.appendChild(titleCell);

        const ratingCell = document.createElement('td');
        if (rating) {
            appendText(ratingCell, 'span', `rating-badge ${ratingBadgeClass(rating)}`, String(rating));
        } else {
            ratingCell.textContent = '-';
        }
        row.appendChild(ratingCell);

        const langCell = document.createElement('td');
        appendText(langCell, 'span', `language-badge language-${language}`, problem.rawLanguage || language);
        row.appendChild(langCell);

        const linksCell = document.createElement('td');
        linksCell.className = 'links-cell';
        const codeLink = appendText(linksCell, 'a', '', 'Code →');
        codeLink.href = githubUrl;
        codeLink.target = '_blank';
        codeLink.rel = 'noopener noreferrer';

        if (problem.problemUrl) {
            const sep = document.createTextNode(' · ');
            linksCell.appendChild(sep);
            const probLink = appendText(linksCell, 'a', 'secondary-link', 'Problem ↗');
            probLink.href = problem.problemUrl;
            probLink.target = '_blank';
            probLink.rel = 'noopener noreferrer';
        }
        row.appendChild(linksCell);

        tbody.appendChild(row);
    }

    if (visibleItems.length < filteredProblems.length) {
        const moreBtn = appendText(
            pagination,
            'button',
            'btn btn-secondary',
            `Load ${Math.min(PAGE_SIZE, filteredProblems.length - visibleItems.length)} More`
        );
        moreBtn.addEventListener('click', () => {
            visibleLimit += PAGE_SIZE;
            renderProblems();
        });
    }
}

function populateFilters() {
    const platformSelect = document.getElementById('platform');
    const platforms = [...new Set(allProblems.map((p) => p.platform))].sort();
    for (const platform of platforms) {
        const option = document.createElement('option');
        option.value = platform;
        option.textContent = platform.charAt(0).toUpperCase() + platform.slice(1);
        platformSelect.appendChild(option);
    }
}

function setupEventListeners() {
    document.getElementById('search').addEventListener('input', applyFilters);
    document.getElementById('collection').addEventListener('change', applyFilters);
    document.getElementById('platform').addEventListener('change', applyFilters);
    document.getElementById('rating').addEventListener('change', applyFilters);
    document.getElementById('language').addEventListener('change', applyFilters);
    document.getElementById('random-btn').addEventListener('click', pickRandomProblem);
    document.getElementById('clear-btn').addEventListener('click', clearFilters);
}

function applyFilters() {
    const search = document.getElementById('search').value.toLowerCase();
    const collection = document.getElementById('collection').value;
    const platform = document.getElementById('platform').value;
    const ratingRange = document.getElementById('rating').value;
    const language = document.getElementById('language').value;

    visibleLimit = PAGE_SIZE;
    filteredProblems = allProblems.filter((problem) => {
        if (search) {
            const code = (problem.code || '').toLowerCase();
            const title = (problem.title || '').toLowerCase();
            const path = (problem.path || '').toLowerCase();
            const rawLang = (problem.rawLanguage || '').toLowerCase();
            if (!code.includes(search) && !title.includes(search) && !path.includes(search) && !rawLang.includes(search)) {
                return false;
            }
        }

        if (collection && problem.source !== collection) {
            return false;
        }

        if (platform && problem.platform !== platform) {
            return false;
        }

        if (ratingRange && problem.rating) {
            const rating = problem.rating;
            if (ratingRange === '800-1200' && (rating < 800 || rating > 1200)) return false;
            if (ratingRange === '1200-1400' && (rating < 1200 || rating > 1400)) return false;
            if (ratingRange === '1400-1600' && (rating < 1400 || rating > 1600)) return false;
            if (ratingRange === '1600-1800' && (rating < 1600 || rating > 1800)) return false;
            if (ratingRange === '1800-2000' && (rating < 1800 || rating > 2000)) return false;
            if (ratingRange === '2000+' && rating < 2000) return false;
        } else if (ratingRange && !problem.rating) {
            return false;
        }

        if (language && problem.language !== language) {
            return false;
        }

        return true;
    });

    renderProblems();
}

function pickRandomProblem() {
    if (filteredProblems.length === 0) {
        alert('No problems to choose from. Try clearing your filters.');
        return;
    }

    const randomIndex = Math.floor(Math.random() * filteredProblems.length);
    const problem = filteredProblems[randomIndex];
    const path = problem.path || '';
    const githubUrl = `https://github.com/prathamkashyap/competitive-programming/blob/main/${path}`;
    window.open(githubUrl, '_blank', 'noopener,noreferrer');
}

function clearFilters() {
    document.getElementById('search').value = '';
    document.getElementById('collection').value = '';
    document.getElementById('platform').value = '';
    document.getElementById('rating').value = '';
    document.getElementById('language').value = '';
    applyFilters();
}
