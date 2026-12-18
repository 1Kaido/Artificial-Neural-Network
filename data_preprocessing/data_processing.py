
from sklearn.datasets import fetch_california_housing
from sklearn.preprocessing import StandardScaler
import pandas as pd

# Load dataset
housing = fetch_california_housing()
X = pd.DataFrame(housing.data)
y = pd.DataFrame(housing.target)
X = X.sample(n=1000, random_state=42)
y = y.loc[X.index]

X = X.reset_index(drop=True)
y = y.reset_index(drop=True)

X_scaler = StandardScaler()
X_scaled = X_scaler.fit_transform(X)

# Scale target
y_scaler = StandardScaler()
y_scaled = y_scaler.fit_transform(y)

# Convert back to DataFrame
X_scaled = pd.DataFrame(X_scaled)
y_scaled = pd.DataFrame(y_scaled)

# Save CSV files without headers or indices
X_scaled.to_csv("datasets/X.csv", index=False, header=False)
y_scaled.to_csv("datasets/y.csv", index=False, header=False)

print("Scaled X and y saved successfully!")
print("X shape:", X_scaled.shape)
print("y shape:", y_scaled.shape)

print("X mean:", X_scaled.mean().round(4).tolist())
print("X std:", X_scaled.std().round(4).tolist())
