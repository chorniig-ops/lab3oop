#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

class Car {
private:
    string brand;
    string color;
    double power;
    double engineVolume;

public:
    Car(string b = "Невідомо", string c = "Невідомо", double p = 100, double v = 1.6) {
        setBrand(b);
        setColor(c);
        setPower(p);
        setEngineVolume(v);
    }

    void setBrand(const string& b) {
        if (b.empty())
            throw "Марка автомобіля не може бути порожньою!";
        brand = b;
    }

    void setColor(const string& c) {
        if (c.empty())
            throw "Колір автомобіля не може бути порожнім!";
        color = c;
    }

    void setPower(double p) {
        if (p <= 0 || p > 2500)
            throw "Потужність має бути в межах від 1 до 2500 к.с.!";
        power = p;
    }

    void setEngineVolume(double v) {
        if (v <= 0 || v > 15.0)
            throw "Об'єм двигуна має бути в межах від 0.1 до 15.0 л!";
        engineVolume = v;
    }

    string getBrand() const { return brand; }
    string getColor() const { return color; }

    double getPower() const {
        if (power <= 0)
            throw "Помилка читання: потужність не встановлена!";
        return power;
    }

    double getEngineVolume() const {
        if (engineVolume <= 0)
            throw "Помилка читання: об'єм двигуна не встановлений!";
        return engineVolume;
    }

    Car& operator+=(double additionalPower) {
        if (additionalPower <= 0)
            throw "Приріст потужності має бути додатним числом!";
        if (power + additionalPower > 2500)
            throw "Перевищено максимально допустиму потужність (2500 к.с.)!";
        power += additionalPower;
        return *this;
    }

    void findCar(const string& searchBrand) const {
        if (brand == searchBrand)
            cout << *this << '\n';
    }

    void findCar(const string& searchBrand, const string& searchColor) const {
        if (brand == searchBrand && color == searchColor)
            cout << *this << '\n';
    }

    void findCar(double minPower, double maxPower) const {
        if (power >= minPower && power <= maxPower)
            cout << *this << '\n';
    }

    friend ostream& operator<<(ostream& out, const Car& car) {
        out << "Марка: " << car.brand << '\n';
        out << "Колір: " << car.color << '\n';
        out << "Потужність: " << car.getPower() << " к.с.\n";
        out << "Об'єм двигуна: " << car.getEngineVolume() << " л\n";
        return out;
    }

    friend istream& operator>>(istream& in, Car& car) {
        string b, c;
        double p, v;

        cout << "Введіть марку авто: ";
        if (!(in >> b))
            throw "Помилка введення марки!";

        cout << "Введіть колір авто: ";
        if (!(in >> c))
            throw "Помилка введення кольору!";

        cout << "Введіть потужність (к.с.): ";
        if (!(in >> p))
            throw "Помилка введення потужності!";

        cout << "Введіть об'єм двигуна (л): ";
        if (!(in >> v))
            throw "Помилка введення об'єму двигуна!";

        car.setBrand(b);
        car.setColor(c);
        car.setPower(p);
        car.setEngineVolume(v);

        return in;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Car* cars = nullptr;

    try {
        int n;
        cout << "Введіть кількість автомобілів (1-10): ";
        if (!(cin >> n) || n < 1 || n > 10)
            throw "Кількість автомобілів має бути від 1 до 10!";

        cars = new Car[n];

        for (int i = 0; i < n; i++) {
            cout << "\nАвтомобіль №" << i + 1 << '\n';
            cin >> cars[i];
        }

        cout << "\n--- Список автомобілів ---\n";
        for (int i = 0; i < n; i++) {
            cout << cars[i] << '\n';
        }

        int choice;
        cout << "Виберіть дію:\n";
        cout << "1 - Наростити потужність (+=).\n";
        cout << "2 - Пошук за маркою.\n";
        cout << "3 - Пошук за маркою та кольором.\n";
        cout << "4 - Пошук за діапазоном потужності.\n";
        cout << "Ваш вибір: ";

        if (!(cin >> choice))
            throw "Помилка введення дії!";

        switch (choice) {
        case 1: {
            int index;
            double addPower;

            cout << "Введіть номер автомобіля (1-" << n << "): ";
            if (!(cin >> index) || index < 1 || index > n)
                throw "Неправильний номер автомобіля!";

            cout << "На скільки к.с. збільшити потужність: ";
            if (!(cin >> addPower))
                throw "Помилка введення величини!";

            cars[index - 1] += addPower;
            cout << "\nПісля нарощування потужності:\n" << cars[index - 1];
            break;
        }
        case 2: {
            string searchBrand;
            bool found = false;
            cout << "Введіть марку для пошуку: ";
            cin >> searchBrand;

            cout << "\nРезультат пошуку:\n";
            for (int i = 0; i < n; i++) {
                if (cars[i].getBrand() == searchBrand) {
                    cars[i].findCar(searchBrand);
                    found = true;
                }
            }
            if (!found) cout << "Автомобілів такої марки не знайдено.\n";
            break;
        }
        case 3: {
            string searchBrand, searchColor;
            bool found = false;
            cout << "Введіть марку для пошуку: ";
            cin >> searchBrand;
            cout << "Введіть колір для пошуку: ";
            cin >> searchColor;

            cout << "\nРезультат пошуку:\n";
            for (int i = 0; i < n; i++) {
                if (cars[i].getBrand() == searchBrand && cars[i].getColor() == searchColor) {
                    cars[i].findCar(searchBrand, searchColor);
                    found = true;
                }
            }
            if (!found) cout << "Автомобілів за заданими критеріями не знайдено.\n";
            break;
        }
        case 4: {
            double minP, maxP;
            bool found = false;
            cout << "Введіть мінімальну потужність: ";
            if (!(cin >> minP)) throw "Помилка введення!";
            cout << "Введіть максимальну потужність: ";
            if (!(cin >> maxP)) throw "Помилка введення!";

            cout << "\nРезультат пошуку:\n";
            for (int i = 0; i < n; i++) {
                if (cars[i].getPower() >= minP && cars[i].getPower() <= maxP) {
                    cars[i].findCar(minP, maxP);
                    found = true;
                }
            }
            if (!found) cout << "Автомобілів у такому діапазоні потужності не знайдено.\n";
            break;
        }
        default:
            cout << "Невідома дія.\n";
            break;
        }
    }
    catch (const char* msg) {
        cout << "\nПомилка: " << msg << '\n';
    }

    delete[] cars;
    cars = nullptr;

    return 0;
}