import pandas as pd

def meltTable(report: pd.DataFrame) -> pd.DataFrame:
    # Melt the DataFrame
    # - id_vars: columns to keep as identifiers (product)
    # - var_name: name of the new column for the quarter 
    # - value_name: name of the new column for sales values
    # - value_vars: columns to unpivot (quarter_1, quarter_2, etc.)
    melted = report.melt(
        id_vars=['product'], 
        var_name='quarter', 
        value_name='sales', 
        value_vars=['quarter_1', 'quarter_2', 'quarter_3', 'quarter_4']
    )
    
    return melted