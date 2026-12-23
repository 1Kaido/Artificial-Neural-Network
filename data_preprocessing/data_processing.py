
import pandas as pd
from sklearn.preprocessing import StandardScaler
from sklearn.model_selection import train_test_split
import os

url = "https://archive.ics.uci.edu/ml/machine-learning-databases/wine-quality/winequality-red.csv"
wine = pd.read_csv(url, sep=';')
X = wine.drop('quality', axis=1)
y = wine[['quality']]

X = X.sample(n=1000, random_state=42)
y = y.loc[X.index]
X_train, X_test, y_train, y_test = train_test_split(
    X, y,
    test_size=0.2,
    random_state=42
)
X_scaler = StandardScaler()
X_train_scaled = X_scaler.fit_transform(X_train)
X_test_scaled = X_scaler.transform(X_test)
y_scaler = StandardScaler()
y_train_scaled = y_scaler.fit_transform(y_train)
y_test_scaled = y_scaler.transform(y_test)
X_train_scaled = pd.DataFrame(X_train_scaled)
X_test_scaled = pd.DataFrame(X_test_scaled)
y_train_scaled = pd.DataFrame(y_train_scaled)
y_test_scaled = pd.DataFrame(y_test_scaled)

os.makedirs("datasets", exist_ok=True)
X_train_scaled.to_csv("datasets/X.csv", index=False, header=False)
y_train_scaled.to_csv("datasets/y.csv", index=False, header=False)
X_test_scaled.to_csv("datasets/X_test.csv", index=False, header=False)
y_test_scaled.to_csv("datasets/y_test.csv", index=False, header=False)

print("completed making csv!!!")