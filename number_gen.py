import random

with open("numbers.txt", "w") as f:
    for _ in range(1023):
        num = random.randint(0, 9)
        f.write(str(num))
