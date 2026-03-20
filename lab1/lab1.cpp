#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

enum Gender{
    Male,
    Female
};

struct Employee {

    string FirstName;
    string LastName;
    string Patronymic;

    string PhoneNumber;

    Gender MyGender;

    Employee() {}

    Employee(string firstName, string lastName, Gender myGender)
    {
        FirstName = firstName;
        LastName = lastName;

        MyGender = myGender;
    }

    Employee(string firstName, string lastName, string patronymic, Gender myGender) : Employee(firstName, lastName, myGender)
    {
        Patronymic = patronymic;
    }

    void PrintFullName() { cout << "Прізвище: " << FirstName << "\nІм'я: " << LastName << "\nПобатькові: " << Patronymic << endl; }

    void PrintShortName() { cout << "Ім'я: " << FirstName << "\t    Прізвище: " << LastName << endl; }

};

class EmployeeList {

private:
    int capacity = 0;     //Виділена довжина масиву
    int length = 0;       //Поточна кількість елементів
    Employee* employees;  //Массив

    bool isSurnamesEqual(string surname1, string surname2) { return (surname1 == surname2); }

    void resizeUp() {
        capacity *= 2;
        Employee* newList = new Employee[capacity];

        for (int i = 0; i < length; i++)
            newList[i] = employees[i];

        delete[] employees;
        employees = newList;
    }

public:

    //Конструктори

    EmployeeList() {
        
        capacity = length = 10;

        employees = new Employee[capacity]
        { 
            Employee("Валентин","Левинський", Gender::Male),
            Employee("Артур","Баландюк", Gender::Male),
            Employee("Леонід","Чайка", Gender::Male),
            Employee("Аркадій","Ленкевич", Gender::Male),
            Employee("Юлія","Вишненко", Gender::Female),
            Employee("Оксана","Ленкевич", Gender::Female),
            Employee("Генріх","Думенко", Gender::Male),
            Employee("Олена","Галива", Gender::Female),
            Employee("Євгеній","Вишненко", Gender::Male),
            Employee("Світалана","Думенко", Gender::Female),
        };
        /*
           Повторюються:

           Думенко
           Ленкевич
           Вишненко
       */
    }

    EmployeeList(int capacity) {
        if (capacity <= 0) capacity = 10;

        this->capacity = capacity;
        employees = new Employee[capacity]{};
    }

    ~EmployeeList() { if (employees) delete[] employees; }

    //Операції зі списком

    void Add(Employee empl) {
        if (!(length < capacity)) resizeUp();

        employees[length++] = empl;
    }

    bool Replace(int index, Employee newEmployee) {
        if (index < 0 || index > length - 1) return false;

        employees[index] = newEmployee;
        return true;
    }

    bool Delete(int index){
        if (index < 0 || index > length - 1) return false;

        for (int i = index + 1; i < length; i++)
            employees[i - 1] = employees[i];
        
        length--;
        return true;
    }

    
    int GetLength() { return length; }

    //Виведення

    void Print() {
        if (length == 0) {
            cout << "Немає елементів";
            return;
        }

        for (int i = 0; i < length; i++) {
            cout << "#" << i << " => ";
            employees[i].PrintShortName();
        }
    }

    void PrintEmployeesWithSurname(string surname) {
        for (int i = 0; i < length; i++)
            if (isSurnamesEqual(surname, employees[i].LastName)) {
                cout << "#" << i << " => ";
                employees[i].PrintShortName();
            }
    }

    void PrintDuplicateSurnames() {

        //Спочатку шукаємо усі прізвища, які зустрічаються більше одного разу

        //Максимальна кількість однакових прізвищ = length / 2
        int DblSrnmMaxAmnt = length / 2;
        int DblSrnmCount = 0;

        string* DblSrnms = new string[DblSrnmMaxAmnt];   //Масив зберігає повторювані прізвища

        //Проходимо циклом увесь масив співробітників
        for (int i = 0; i < length - 1; i++)
        {
            //Прізвище поточного співробітника
            string SrchdSrnm = employees[i].LastName;
            
            bool SrnmIsFound = false;

            //Перевіряємо чи було вже це прізвище записано раніше
            for (int j = 0; j < DblSrnmCount; j++) {
                if (isSurnamesEqual(DblSrnms[j], SrchdSrnm)) {
                    SrnmIsFound = true;
                    break;
                }
            }
            //Якщо так, пропускаємо ітерацію
            if (SrnmIsFound) continue;


            //Інакше шукаємо таке ж прізвище далі у масиві
            for (int j = i + 1; j < length; j++)
            {
                if (isSurnamesEqual(employees[j].LastName, SrchdSrnm)) {    //Якщо таке ж прізвище зустрілося
                    if(DblSrnmCount < DblSrnmMaxAmnt) DblSrnms[DblSrnmCount++] = employees[j].LastName; //Додаємо у масив
                    break;
                }
            }
        }
        //Кінець пошуку прізвищ

        
        //Тепер маючи масив повторюваних прізвищ, витягаємо їх по черзі зі списку та виводимо

        for (int i = 0; i < DblSrnmCount; i++) {
            
            cout << "Прізвище \"" << DblSrnms[i] << "\":\n\n";

            PrintEmployeesWithSurname(DblSrnms[i]);
            
            cout << "\n\n\n";
        
        }

        delete[] DblSrnms;  //Видаляємо тимчасовий масив
    }
};


//Функції введення з консолі

Employee InputEmployee() {

    string firstName, lastName;
    char gender;

    cin.ignore();
    cout << "Введіть ім'я: ";
    getline(cin, firstName);
    cout << "Введіть прізвище: ";
    getline(cin, lastName);
    cout << "Введіть стать (ч/ж): ";
    cin >> gender;
    
    Gender g = (gender == 'ч') ? Gender::Male : Gender::Female;

    Employee p(firstName, lastName, g);
    return p;
}

EmployeeList* InputList() {

    int size;
    do {
        cout << "#Введіть початковий розмір массиву: ";
        cin >> size;
        system("cls");
    } while (size <= 0);

    EmployeeList* list = new EmployeeList(size);

    for (int i = 0; i < size; i++) {
        cout << "#Введіть співробітника №" << i + 1 << "\n";
        list->Add(InputEmployee());
        cout << "\n";
    }

    return list;
}



int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    
    EmployeeList* list = NULL;

    //Вибір масиву з яким працювати (стандартний, або введений)
    char answ;
    do {
        cout << "#0 => Використати стандартний ліст\n";
        cout << "#1 => Ввести свій\n";

        cin >> answ;

        system("cls");

        switch (answ){
        case '0':
            list = new EmployeeList();
            answ = 'e';
            break;
        case '1':
            list = InputList();
            answ = 'e';
            break;
        }

        system("cls");

    } while (answ != 'e');


    //Якщо введення не вдалося, робимо дефолтний ліст
    if (!list) list = new EmployeeList();


    //Дії з лістом
    do
    {
        cout << "Вибір дії\n\n";

        cout << "#0 - Вевести повний список\n";
        cout << "#1 - Вевести співробітників за прізвищем\n";
        cout << "#2 - Вевести співробітників із однаковими прізвищами\n";
        cout << "#3 - Замінити дані\n";
        cout << "#4 - Видалити елемент\n";
        cout << "#5 - Додати елемент\n";

        cout << "\n#e - вихід\n\n";

        cin >> answ;

        system("cls");
        
        switch (answ) {
        case '0':   //Вивід списку
            list->Print();
            break;
        case '1':   //Вивід за вказаним прізвищем
            char surname[50];
            cout << "Введіть прізвище: ";
            cin.ignore();
            cin.getline(surname, 50);

            cout << "\n";
            list->PrintEmployeesWithSurname(surname);

            break;
        case '2':   //Вивід із однаковими прізвищами
            list->PrintDuplicateSurnames();
            break;
        case '3':{  //Заміна елементу
            
            if (list->GetLength() == 0) {
                cout << "Заміна неможлива, немає елементів!";
                break;
            }
            
            list->Print();
            int index;
            cout << "\n\n";

            cout << "Індекс елементу для заміни [0 - " << list->GetLength() - 1 << "]\n";
            do {
                cout << "Відповідь: ";
                cin >> index;
            } while (index < -1 || index > list->GetLength() - 1);

            cout << "\nВведіть новий елемент\n\n";
            if (list->Replace(index, InputEmployee())) cout << "\n\nЗаміна успішна!";
            else cout << "\n\nЗаміна невдала";

            break;
        }
        case '4': { //Видалення

            if (list->GetLength() == 0) {
                cout << "Видалення неможливе, немає елементів!";
                break;
            }

            list->Print();
            int index;
            cout << "\n\n";

            cout << "Індекс елементу для видалення [0 - " << list->GetLength() - 1 << "]\n";
            do {
                cout << "Відповідь: ";
                cin >> index;
            } while (!(list->Delete(index)));

            cout << "\n\nВидалення успішне!";
            break;
        }
        case '5':   //Додавання
            list->Add(InputEmployee());
            cout << "\n\nДодавання успішне!";
            break;
        }

        cout << "\n\n\n";
    } while (answ != 'e');


    if (list) delete list;
}