import pandas as pd
from sklearn.tree import DecisionTreeRegressor
import joblib

df = pd.read_csv("runtime_data.csv",
                 names=["scheduler","tq","at","bt","wt","tat"])

X = df[["at","bt"]]
y = df["wt"]   # minimize waiting time

model = DecisionTreeRegressor()
model.fit(X, y)

joblib.dump(model, "scheduler_model.pkl")

print("ML model trained and saved")