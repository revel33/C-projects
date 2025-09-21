#include "CarDatabase.h"
#include "structures.h"
#include <fstream>
#include <cctype>

CarDatabase& CarDatabase::operator=(CarDatabase& other) {
    if (this != &other) {
        delete[] cars;
        size = other.size;
        cars = new CAR[size];
        for (int i = 0; i < size; i++) {
            cars[i] = other.cars[i];
        }
    }
    return *this;
}

ifstream& operator>>(ifstream& file_in, CarDatabase& cd) {
    string filename;
    cout << "Введите имя файла: ";
    cin >> filename;
    file_in.open(filename);
    if (!file_in.is_open()) {
        cout << "Не удалось открыть файл " << filename << endl;
        return file_in;
    }

    delete[] cd.cars;
    cd.cars = NULL;
    cd.size = 0;
    CAR temp;
    string surname, initials;

    while (file_in >> temp.number.series >> temp.number.number >> temp.number.region_code
        >> surname >> initials >> temp.year >> temp.brand >> temp.model) {
        cd.size++;
    }
    file_in.close();

    file_in.open(filename);
    if (!file_in.is_open()) {
        cout << "Не удалось открыть файл повторно" << filename << endl;
        return file_in;
    }

    cd.cars = new CAR[cd.size];
    if (!cd.cars) {
        cout << "Ошибка выделения памяти" << endl;
        file_in.close();
        return file_in;
    }

    for (int i = 0; i < cd.size; i++) {
        file_in >> cd.cars[i].number.series >> cd.cars[i].number.number
            >> cd.cars[i].number.region_code >> surname >> initials
            >> cd.cars[i].year >> cd.cars[i].brand >> cd.cars[i].model;
        cd.cars[i].owner_name = surname + " " + initials;
    }

    file_in.close();
    cout << "Данные загружены. Записей: " << cd.size << endl;
    return file_in;
}

void CarDatabase::addCarFromUserInput() {
    CAR* new_cars = new CAR[size + 1];

    for (int i = 0; i < size; i++) {
        new_cars[i] = cars[i];
    }

    CAR newCar;
    string surname, initials;
    cout << "Введите серию номерного знака: ";
    cin >> newCar.number.series;
    cout << "Введите номер: ";
    cin >> newCar.number.number;
    cout << "Введите код региона: ";
    cin >> newCar.number.region_code;
    cout << "Введите ФИО владельца: ";
    cin >> surname >> initials;
    newCar.owner_name = surname + " " + initials;
    cout << "Введите год выпуска: ";
    cin >> newCar.year;
    cout << "Введите марку автомобиля: ";
    cin >> newCar.brand;
    cout << "Введите модель автомобиля: ";
    cin >> newCar.model;

    new_cars[size] = newCar;
    delete[] cars;
    cars = new_cars;
    size++;
    cout << "Запись добавлена." << endl;
}

void CarDatabase::deleteCarByUserInput() {
    int index;
    cout << "Введите номер записи для удаления (1-" << size << "): ";
    cin >> index;

    if (index < 1 || index >= size) {
        cout << "Такой строки нет";
        return;
    }
    cout << "Удаляемая строка:" << endl;
    cout << string(98, '-') << endl;
    cout << left << "|" << setw(5) << "№" << "|" << setw(10) << "Серия" << "|" << setw(10) << "Номер"
        << "|" << setw(8) << "Регион" << "|" << setw(20) << "Владелец" << "|" << setw(6) << "Год"
        << "|" << setw(15) << "Марка" << "|" << setw(15) << "Модель" << "|" << endl;
    cout << string(98, '-') << endl;
    cout << "|" << setw(5) << index - 1 << "|" << setw(10) << cars[index - 1].number.series 
        << "|" << setw(10) << cars[index - 1].number.number << "|" << setw(8) << cars[index - 1].number.region_code 
        << "|" << setw(20) << cars[index - 1].owner_name << "|" << setw(6) << cars[index - 1].year 
        << "|" << setw(15) << cars[index - 1].brand << "|" << setw(15) << cars[index - 1].model << "|" << endl;
    cout << string(98, '-') << endl;
    char choice;
    cout << "Удалить?(y/n): "; 
    cin >> choice;
    if (choice == 'n') {
        return;
    }
    else {
        CAR* new_cars = new CAR[size - 1];
        int new_index = 0;
        for (int i = 0; i < size; i++) {
            if (i != (index - 1)) {
                new_cars[new_index++] = cars[i];
            }
        }
        delete[] cars;
        cars = new_cars;
        size--;
        cout << "Запись удалена." << endl;
    }
}

void CarDatabase::sortByYear() {
    CAR t;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (cars[j].year > cars[j + 1].year) {
                t = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = t;
            }
        }
    }
    cout << "Сортировка по году выпуска завершена." << endl;
}

void CarDatabase::sortByBrand() {
    CAR t;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            string brand1 = cars[j].brand;
            string brand2 = cars[j + 1].brand;

            for (char& c : brand1) c = tolower(c);
            for (char& c : brand2) c = tolower(c);

            if (brand1 > brand2) {
                t = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = t;
            }
        }
    }
    cout << "Сортировка по марке завершена." << endl;
}

int operator>(CAR_NUMBER a, CAR_NUMBER b) {
    if (a.series > b.series) return 1;
    if ((a.series == b.series) && (a.number > b.number)) return 1;
    if ((a.series == b.series) && (a.number == b.number) && (a.region_code > b.region_code)) return 1;
    return 0;
}

void CarDatabase::sortByCarNumber() {
    CAR t;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (cars[j].number > cars[j + 1].number) {
                t = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = t;
            }
        }
    }
    cout << "Сортировка по номеру завершена." << endl;
}

int operator>(CAR a, CAR b) {
    if (a.brand > b.brand) {
        return 1;
    }
    if ((a.brand == b.brand) && (a.owner_name > b.owner_name)) {
        return 1;
    }
    return 0;
}

void CarDatabase::sortByBrandAndName() {
    CAR t;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (cars[j] > cars[j + 1]) {
                t = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = t;
            }
        }
    }
    cout << "Сортировка по названию марки, а при совпадении по ФИО выпуска завершена." << endl;
}

ostream& operator<<(ostream& out, const CAR& a) {
    out << "|" << setw(10) << a.number.series << "|" << setw(10) << a.number.number
        << "|" << setw(8) << a.number.region_code << "|" << setw(20) << a.owner_name
        << "|" << setw(6) << a.year << "|" << setw(15) << a.brand << "|" << setw(15) << a.model << "|" << endl;
    return out;
}

ostream& operator<<(ostream& out, CarDatabase& cd) {
    out << string(98, '-') << endl;
    out << left << "|" << setw(5) << "№" << "|" << setw(10) << "Серия" << "|" << setw(10) << "Номер"
        << "|" << setw(8) << "Регион" << "|" << setw(20) << "Владелец" << "|" << setw(6) << "Год"
        << "|" << setw(15) << "Марка" << "|" << setw(15) << "Модель" << "|" << endl;
    out << string(98, '-') << endl;
    for (int i = 0; i < cd.size; i++) {
        out << "|" << setw(5) << i + 1;
        out << cd.cars[i];
    }
    out << string(98, '-') << endl;
    return out;
}

ofstream& operator<<(ofstream& file_out, CarDatabase& cd) {
    string filename;
    cout << "Введите имя файла: ";
    cin >> filename;
    file_out.open(filename);
    if (!file_out.is_open()) {
        cout << "Не удалось открыть файл" << filename << endl;
        return file_out;
    }

    file_out << string(98, '-') << endl;
    file_out << left << "|" << setw(5) << "№" << "|" << setw(10) << "Серия" << "|" << setw(10) << "Номер"
        << "|" << setw(8) << "Регион" << "|" << setw(20) << "Владелец" << "|" << setw(6) << "Год"
        << "|" << setw(15) << "Марка" << "|" << setw(15) << "Модель" << "|" << endl;
    file_out << string(98, '-') << endl;
    for (int i = 0; i < cd.size; i++) {
        file_out << "|" << setw(5) << i + 1 << cd.cars[i];
    }
    file_out << string(98, '-') << endl;

    file_out.close();
    return file_out;
}