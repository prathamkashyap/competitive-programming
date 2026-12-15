import pandas as pd

def pivotTable(weather: pd.DataFrame) -> pd.DataFrame:
    # Pivot the DataFrame
    # - index: month (rows)
    # - columns: city (new columns)
    # - values: temperature (cell values)
    pivoted = weather.pivot(index='month', columns='city', values='temperature')
    
    # Reset the column names to remove the 'city' column name
    pivoted.columns.name = None
    
    # Sort the index to match the example output
    pivoted = pivoted.sort_index()
    
    return pivoted