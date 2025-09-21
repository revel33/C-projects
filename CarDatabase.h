#pragma once
#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include "structures.h"

using namespace std;

class CarDatabase {
protected:
    CAR* cars;
    int size;

public:
    CarDatabase() : cars(NULL), size(0) {}

    CarDatabase(const CarDatabase& other) : size(other.size) {
        if (size > 0) {
            cars = new CAR[size];
            for (int i = 0; i < size; i++) {
                cars[i] = other.cars[i];
            }
        }
        else {
            cars = NULL;
        }
    }

    ~CarDatabase() {
        delete[] cars;
    }

    CarDatabase& operator=(CarDatabase& other);

    void addCarFromUserInput();
    void deleteCarByUserInput();
    void sortByYear();
    void sortByBrand();
    void sortByCarNumber();
    void sortByBrandAndName();

    friend ostream& operator<<(ostream& out, CarDatabase& cd);
    friend ifstream& operator>>(ifstream& file_in, CarDatabase& cd);
    friend ofstream& operator<<(ofstream& file_out, CarDatabase& cd);
};

int operator>(CAR_NUMBER a, CAR_NUMBER b);
int operator>(CAR a, CAR b);
ostream& operator<<(ostream& out, const CAR& a);


