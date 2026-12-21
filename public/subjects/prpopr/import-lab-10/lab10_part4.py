from sklearn.linear_model import Ridge


class Hunter:
    def __init__(self, x, y, energy, model):
        self.x = x
        self.y = y
        self.energy = energy
        self.model = model
        self.steps = 0
        self.rests = 0

    def hunt(self, prey_x, prey_y):
        while (self.x, self.y) != (prey_x, prey_y):
            distance = abs(prey_x - self.x) + abs(prey_y - self.y)
            predicted_steps = self.model.predict([[distance, self.energy]])[0]
            if self.energy <= 0 or self.energy < predicted_steps:
                self.energy += 10
                self.rests += 1
            else:
                if self.x < prey_x:
                    self.x += 1
                elif self.x > prey_x:
                    self.x -= 1
                elif self.y < prey_y:
                    self.y += 1
                else:
                    self.y -= 1
                self.energy -= 1
                self.steps += 1


def hunting_demo():
    print("Охота: проверка разных условий и применение ИИ")
    training = []
    answers = []
    for distance in range(1, 31):
        for energy in (5, 10, 20):
            training.append([distance, energy])
            answers.append(distance)
    model = Ridge(alpha=1.0)
    model.fit(training, answers)

    situations = [
        (0, 0, 5, 8, 7),
        (15, 2, 20, 3, 10),
        (20, 20, 7, 4, 4)
    ]
    for number, (x, y, energy, prey_x, prey_y) in enumerate(situations, 1):
        hunter = Hunter(x, y, energy, model)
        hunter.hunt(prey_x, prey_y)
        print("Ситуация", number, "— старт:", (x, y), "добыча:", (prey_x, prey_y),
              "энергия:", energy)
        print("Поймана за", hunter.steps, "шагов; отдыхов:", hunter.rests,
              "остаток энергии:", hunter.energy)


hunting_demo()
