#include "SearchResult.h"
#include "structures.h"

SearchResult& SearchResult::operator=(SearchResult& other) {
    GroupList::operator=(other);
    if (this != &other) {
        delete[] result;
        result_size = other.result_size;
        result = new CAR[result_size];
        for (int i = 0; i < result_size; i++) {
            result[i] = other.result[i];
        }
    }
    if (this != &other) {
        delete[] result2;
        result_size2 = other.result_size2;
        result2 = new CAR[result_size2];
        for (int i = 0; i < result_size2; i++) {
            result2[i] = other.result2[i];
        }
    }
    return *this;
}

ostream& operator<<(ostream& out, SearchResult& sr) {
    out << string(98, '-') << endl;
    out << left << "|" << setw(5) << "№" << "|" << setw(10) << "Серия" << "|" << setw(10) << "Номер"
        << "|" << setw(8) << "Регион" << "|" << setw(20) << "Владелец" << "|" << setw(6) << "Год"
        << "|" << setw(15) << "Марка" << "|" << setw(15) << "Модель" << "|" << endl;
    out << string(98, '-') << endl;
    for (int i = 0; i < sr.result_size; i++) {
        out << "|" << setw(5) << i + 1;
        out << sr.result[i];
    }
    out << string(98, '-') << endl;

    out << string(98, '-') << endl;
    out << left << "|" << setw(5) << "№" << "|" << setw(10) << "Серия" << "|" << setw(10) << "Номер"
        << "|" << setw(8) << "Регион" << "|" << setw(20) << "Владелец" << "|" << setw(6) << "Год"
        << "|" << setw(15) << "Марка" << "|" << setw(15) << "Модель" << "|" << endl;
    out << string(98, '-') << endl;
    for (int i = 0; i < sr.result_size2; i++) {
        out << "|" << setw(5) << i + 1;
        out << sr.result2[i];
    }
    out << string(98, '-') << endl;

    return out;
}

ofstream& operator<<(ofstream& file_out, SearchResult& sr) {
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
    for (int i = 0; i < sr.result_size; i++) {
        file_out << "|" << setw(5) << i + 1 << sr.result[i];
    }
    file_out << string(98, '-') << endl;

    file_out << string(98, '-') << endl;
    file_out << left << "|" << setw(5) << "№" << "|" << setw(10) << "Серия" << "|" << setw(10) << "Номер"
        << "|" << setw(8) << "Регион" << "|" << setw(20) << "Владелец" << "|" << setw(6) << "Год"
        << "|" << setw(15) << "Марка" << "|" << setw(15) << "Модель" << "|" << endl;
    file_out << string(98, '-') << endl;
    for (int i = 0; i < sr.result_size2; i++) {
        file_out << "|" << setw(5) << i + 1 << sr.result2[i];
    }
    file_out << string(98, '-') << endl;

    file_out.close();
    return file_out;
}

void SearchResult::sortByOwnerName() {
    CAR t;
    for (int i = 0; i < result_size - 1; i++) {
        for (int j = 0; j < result_size - i - 1; j++) {
            string name1 = result[j].owner_name;
            string name2 = result[j + 1].owner_name;

            for (char& c : name1) c = tolower(c);
            for (char& c : name2) c = tolower(c);

            if (name1 > name2) {
                t = result[j];
                result[j] = result[j + 1];
                result[j + 1] = t;
            }
        }
    }
    cout << "Сортировка по марке завершена." << endl;
}

void SearchResult::sortByCarNumber() {
    CAR t;
    for (int i = 0; i < result_size - 1; i++) {
        for (int j = 0; j < result_size - i - 1; j++) {
            if (result[j].number > result[j + 1].number) {
                t = result[j];
                result[j] = result[j + 1];
                result[j + 1] = t;
            }
        }
    }
    cout << "Сортировка по номеру завершена." << endl;
}

void SearchResult::sortByBrandAndName() {
    CAR t;
    for (int i = 0; i < result_size2 - 1; i++) {
        for (int j = 0; j < result_size2 - i - 1; j++) {
            if (result2[j] > result2[j + 1]) {
                t = result2[j];
                result2[j] = result2[j + 1];
                result2[j + 1] = t;
            }
        }
    }
    cout << "Сортировка по названию марки, а при совпадении по ФИО выпуска завершена." << endl;
}

void SearchResult::searchByBrand() {
    string br;
    CAR* c;
    c = new CAR[size];
    cout << "Введите название марки: ";
    cin >> br;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (cars[i].brand == br) {
            c[count] = cars[i];
            count++;
        }
    }
    delete[] result;
    result = new CAR[count];
    for (int i = 0; i < count; i++) {
        result[i] = c[i];
    }
    result_size = count;
    delete[] c;
}

void SearchResult::searchByYear() {
    int y;
    CAR* c;
    c = new CAR[size];
    cout << "Введите год выпуска: ";
    cin >> y;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (cars[i].year == y) {
            c[count] = cars[i];
            count++;
        }
    }
    delete[] result2;
    result2 = new CAR[count];
    for (int i = 0; i < count; i++) {
        result2[i] = c[i];
    }
    result_size2 = count;
    delete[] c;
}