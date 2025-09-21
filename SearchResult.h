#pragma once
#include "GroupList.h"
#include "structures.h"

class SearchResult : public GroupList {
protected:
    CAR* result;
    int result_size;
    CAR* result2;
    int result_size2;
public:
    SearchResult() : result(NULL), result_size(0), result2(NULL), result_size2(0) {}

    SearchResult(const SearchResult& other) : result_size(other.result_size), result_size2(other.result_size2), GroupList(other) {
        if (result_size > 0) {
            result = new CAR[result_size];
            for (int i = 0; i < result_size; i++) {
                result[i] = other.result[i];
            }
        }
        else {
            result = NULL;
        }
        if (result_size2 > 0) {
            result2 = new CAR[result_size2];
            for (int i = 0; i < result_size2; i++) {
                result2[i] = other.result2[i];
            }
        }
        else {
            result2 = NULL;
        }
    }

    ~SearchResult() {
        delete[] result;
        delete[] result2;
    }

    SearchResult& operator=(SearchResult& other);

    void sortByOwnerName();
    void sortByCarNumber();
    void sortByBrandAndName();
    void searchByBrand();
    void searchByYear();

    friend ostream& operator<<(ostream& out, SearchResult& sr);
    friend ofstream& operator<<(ofstream& file_out, SearchResult& sr);
};

