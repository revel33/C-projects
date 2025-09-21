#pragma once
#include "CarDatabase.h"
#include "structures.h"

using namespace std;

class GroupList : public CarDatabase {
protected:
    CAR_BRAND* brands;
    int brands_size;
    CAR_YEAR* years;
    int years_size;
public:
    GroupList() : brands(NULL), brands_size(0), years(NULL), years_size(0) {}

    GroupList(const GroupList& other) : brands_size(other.brands_size), years_size(other.years_size), CarDatabase(other) {
        if (brands_size > 0) {
            brands = new CAR_BRAND[brands_size];
            for (int i = 0; i < brands_size; i++) {
                brands[i] = other.brands[i];
            }
        }
        else {
            brands = NULL;
        }
        if (years_size > 0) {
            years = new CAR_YEAR[years_size];
            for (int i = 0; i < years_size; i++) {
                years[i] = other.years[i];
            }
        }
        else {
            years = NULL;
        }
    }

    ~GroupList() {
        delete[] brands;
        delete[] years;
    }

    GroupList& operator=(GroupList& other);

    void sortByBrand();
    void sortByBrandCount();
    void sortByYear();
    void sortByYearCount();
    void makeList();
    void makeList2();

    friend ostream& operator<<(ostream& out, GroupList& gl);
    friend ofstream& operator<<(ofstream& file_out, GroupList& gl);
};



