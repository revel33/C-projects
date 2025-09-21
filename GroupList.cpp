#include "GroupList.h"
#include "structures.h"

GroupList& GroupList::operator=(GroupList& other) {
    CarDatabase :: operator=(other);

    if (this != &other) {
        delete[] brands;
        brands_size = other.brands_size;
        brands = new CAR_BRAND[brands_size];
        for (int i = 0; i < brands_size; i++) {
            brands[i] = other.brands[i];
        }
    }
    
    if (this != &other) {
        delete[] years;
        years_size = other.years_size;
        years = new CAR_YEAR[years_size];
        for (int i = 0; i < years_size; i++) {
            years[i] = other.years[i];
        }
    }

    return *this;
}

ostream& operator<<(ostream& out, GroupList& gl) {
    out << string(30, '-') << endl;
    out << left << "|" << setw(14) << "Марка" << "|" << setw(13) << "Количество" << "|" << endl;
    out << string(30, '-') << endl;
    for (int i = 0; i < gl.brands_size; i++) {
        out << "|" << setw(14) << gl.brands[i].brand
            << "|" << setw(13) << gl.brands[i].brand_count << "|" << endl;
    }
    out << string(30, '-') << endl;

    out << string(30, '-') << endl;
    out << left << "|" << setw(14) << "Год выпуска" << "|" << setw(13) << "Количество" << "|" << endl;
    out << string(30, '-') << endl;
    for (int i = 0; i < gl.years_size; i++) {
        out << "|" << setw(14) << gl.years[i].year
            << "|" << setw(13) << gl.years[i].year_count << "|" << endl;
    }
    out << string(30, '-') << endl;

    return out;
}

ofstream& operator<<(ofstream& file_out, GroupList& gl) {
    string filename;
    cout << "Введите имя файла: ";
    cin >> filename;
    file_out.open(filename);
    if (!file_out.is_open()) {
        cout << "Не удалось открыть файл" << filename << endl;
        return file_out;
    }

    file_out << string(30, '-') << endl;
    file_out << left << "|" << setw(14) << "Марка" << "|" << setw(13) << "Количество" << "|" << endl;
    file_out << string(30, '-') << endl;
    for (int i = 0; i < gl.brands_size; i++) {
        file_out << "|" << setw(14) << gl.brands[i].brand
            << "|" << setw(13) << gl.brands[i].brand_count << "|" << endl;
    }
    file_out << string(30, '-') << endl;

    file_out << string(30, '-') << endl;
    file_out << left << "|" << setw(14) << "Год выпуска" << "|" << setw(13) << "Количество" << "|" << endl;
    file_out << string(30, '-') << endl;
    for (int i = 0; i < gl.years_size; i++) {
        file_out << "|" << setw(14) << gl.years[i].year
            << "|" << setw(13) << gl.years[i].year_count << "|" << endl;
    }
    file_out << string(30, '-') << endl;

    file_out.close();
    cout << "Перечни сохранены в файл.";
    return file_out;
}



void GroupList::sortByBrand() {
    bool swapped;
    for (int i = 0; i < brands_size - 1; i++) {
        swapped = false;
        for (int j = 0; j < brands_size - i - 1; j++) {
            if (brands[j].brand > brands[j + 1].brand) {
                CAR_BRAND temp = brands[j];
                brands[j] = brands[j + 1];
                brands[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void GroupList::sortByBrandCount() {
    bool swapped;
    for (int i = 0; i < brands_size - 1; i++) {
        swapped = false;
        for (int j = 0; j < brands_size - i - 1; j++) {
            if (brands[j].brand_count > brands[j + 1].brand_count) {
                CAR_BRAND temp = brands[j];
                brands[j] = brands[j + 1];
                brands[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void GroupList::sortByYear() {
    bool swapped;
    for (int i = 0; i < years_size - 1; i++) {
        swapped = false;
        for (int j = 0; j < years_size - i - 1; j++) {
            if (years[j].year > years[j + 1].year) {
                CAR_YEAR temp = years[j];
                years[j] = years[j + 1];
                years[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void GroupList::sortByYearCount() {
    bool swapped;
    for (int i = 0; i < years_size - 1; i++) {
        swapped = false;
        for (int j = 0; j < years_size - i - 1; j++) {
            if (years[j].year_count > years[j + 1].year_count) {
                CAR_YEAR temp = years[j];
                years[j] = years[j + 1];
                years[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void GroupList::makeList() {
    delete[] brands;
    brands = NULL;
    brands_size = 0;
    CAR_BRAND* cb = new CAR_BRAND[size];
    int unique_count = 0;
    for (int i = 0; i < size; i++) {
        bool found = false;
        for (int j = 0; j < unique_count; j++) {
            if (cb[j].brand == cars[i].brand) {
                cb[j].brand_count++;
                found = true;
                break;
            }
        }
        if (!found) {
            cb[unique_count].brand = cars[i].brand;
            cb[unique_count].brand_count = 1;
            unique_count++;
        }
    }
    brands = new CAR_BRAND[unique_count];
    for (int j = 0; j < unique_count; j++) {
        brands[j] = cb[j];
    }
    brands_size = unique_count;
    delete[] cb;
}

void GroupList::makeList2() {
    delete[] years;
    years = NULL;
    years_size = 0;
    CAR_YEAR* cy = new CAR_YEAR[size];
    int unique_count = 0;
    for (int i = 0; i < size; i++) {
        bool found = false;
        for (int j = 0; j < unique_count; j++) {
            if (cy[j].year == cars[i].year) {
                cy[j].year_count++;
                found = true;
                break;
            }
        }
        if (!found) {
            cy[unique_count].year = cars[i].year;
            cy[unique_count].year_count = 1;
            unique_count++;
        }
    }
    years = new CAR_YEAR[unique_count];
    for (int j = 0; j < unique_count; j++) {
        years[j] = cy[j];
    }
    years_size = unique_count;
    delete[] cy;
}