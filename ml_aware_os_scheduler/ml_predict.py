import sys
import joblib

at = int(sys.argv[1])
bt = int(sys.argv[2])

model = joblib.load("scheduler_model.pkl")
pred = model.predict([[at, bt]])

print(int(pred[0]))