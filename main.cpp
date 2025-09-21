#include "CarDatabase.h"
#include "GroupList.h"
#include "SearchResult.h"
#include "structures.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    SearchResult a;
    int choice;
    ifstream file_in;
    ofstream file_out;

    do {
        cout << "\nМеню:\n"
            << "1. Загрузить из файла\n"
            << "2. Вывести на экран\n"
            << "3. Сохранить в файл\n"
            << "4. Добавить запись\n"
            << "5. Удалить запись\n"
            << "6. Сортировать по году выпуска\n"
            << "7. Сортировать по марке\n"
            << "8. Сортировать по номеру\n"
            << "9. Сортировать по марке, а при совпадении по ФИО\n"
            << "10. Сформировать перечень марок автомобилей\n"
            << "11. Вывод перечней на экран\n"
            << "12. Сохранить перечни в файл\n"
            << "13. Сортировать перечень марок автомобилей по марке\n"
            << "14. Сортировать перечень  марок  автомобилей по количеству\n"
            << "15. Сформировать перечень годов выпуска\n"
            << "16. Сортировать перечень годов выпуска по году\n"
            << "17. Сортировать перечень годов выпуска по количеству\n"
            << "18. Поиск автомобилей заданной марки\n"
            << "19. Вывести результаты поиска на экран\n"
            << "20. Сохранить результаты поиска в текстовый файл\n"
            << "21. Сортировка автомобили заданной марки по ФИО\n"
            << "22. Сортировка автомобили заданной марки по номеру\n"
            << "23. Поиск автомобилей заданного года выпуска\n"
            << "24. Сортировать автомобили заданного года по марке, а при совпадении по ФИО\n"
            << "25. Проверка конструкторов копирования\n"
            << "26. Проверка операций присваивания\n"
            << "27. Выход\n"
            << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1:
            file_in >> a;
            break;
        case 2:
            cout << static_cast<CarDatabase&>(a);
            break;
        case 3:
            file_out << static_cast<CarDatabase&>(a);
            break;
        case 4:
            a.CarDatabase::addCarFromUserInput();
            break;
        case 5:
            a.CarDatabase::deleteCarByUserInput();
            break;
        case 6:
            a.CarDatabase::sortByYear();
            break;
        case 7:
            a.CarDatabase::sortByBrand();
            break;
        case 8:
            a.CarDatabase::sortByCarNumber();
            break;
        case 9:
            a.CarDatabase::sortByBrandAndName();
            break;
        case 10:
            a.makeList();
            break;
        case 11:
            cout << static_cast<GroupList&>(a);
            break;
        case 12:
            file_out << static_cast<GroupList&>(a);
            break;
        case 13:
            a.GroupList::sortByBrand();
            break;
        case 14:
            a.GroupList::sortByBrandCount();
            break;
        case 15:
            a.makeList2();
            break;
        case 16:
            a.GroupList::sortByYear();
            break;
        case 17:
            a.GroupList::sortByYearCount();
            break;
        case 18:
            a.searchByBrand();
            break;
        case 19:
            cout << static_cast<SearchResult&>(a);
            break;
        case 20: 
            file_out << static_cast<SearchResult&>(a);
            break;
        case 21: 
            a.SearchResult::sortByBrand();
            break;
        case 22:
            a.SearchResult::sortByCarNumber();
            break;
        case 23:
            a.searchByYear();
            break;
        case 24:
            a.SearchResult::sortByBrandAndName();
            break;
        case 25: {
            SearchResult b(a);
            cout << static_cast<CarDatabase&>(b) << static_cast<CarDatabase&>(a);
            cout << static_cast<GroupList&>(b) << static_cast<GroupList&>(a);
            cout << static_cast<SearchResult&>(b) << static_cast<SearchResult&>(a);
        }
               break;
        case 26: {
            SearchResult b,c;
            c = b = a;
            cout << static_cast<CarDatabase&>(c) << static_cast<CarDatabase&>(b) << static_cast<CarDatabase&>(a);
            cout << static_cast<GroupList&>(c) << static_cast<GroupList&>(b) << static_cast<GroupList&>(a);
            cout << static_cast<SearchResult&>(c) << static_cast<SearchResult&>(b) << static_cast<SearchResult&>(a);
        }
               break;
        case 27:
            cout << "Выход из программы." << endl;
            break;
        default:
            cout << "Неверный выбор. Попробуйте снова." << endl;
        }
    } while (choice != 27);

    return 0;
}