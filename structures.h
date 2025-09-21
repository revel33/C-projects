#pragma once

using namespace std;

struct CAR_NUMBER {
    string series;
    string number;
    string region_code;
};

struct CAR {
    CAR_NUMBER number;
    string owner_name;
    unsigned int year;
    string brand;
    string model;
};

struct CAR_BRAND {
    string brand;
    int brand_count;
};

struct CAR_YEAR {
    unsigned int year;
    int year_count;
};


