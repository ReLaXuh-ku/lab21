#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
#include <vector>
#include <cstdlib>
using namespace std;
struct Student
{
    string Name;
    bool Sex;
    short Group;
    short Number;
    int Grades;
};
struct ForGrades
{
    float Grade;
    short Index;
};
bool IsFileEmpty()
{
    fstream File;
    File.open("C:\\Users\\User\\source\\lab21\\lab21\\Database.txt");
    if (!File.is_open())
    {
        cout << "Открыть файл не удалось" << endl;
        return 0;
    }
    else
    {
        File.seekg(0, ios::end);
        bool Statement = (File.tellg() == 0);
        File.close();
        return Statement;
    }
}
short FileCount()
{
    short Count = 0;
    ifstream File;
    File.open("C:\\Users\\User\\source\\lab21\\lab21\\Database.txt");
    if (!File.is_open())
    {
        cout << "Открыть файл не удалось" << endl;
        return 1;
    }
    else 
    {
        while (!File.eof())
        {
            Count++;
        }
        File.close();
        return Count / 5;
    }
}
bool ReturnStudents(struct Student Info, vector <struct Student>& students)
{
    short Count = 0;
    string Str;
    fstream File;
    File.open("C:\\Users\\User\\source\\lab21\\lab21\\Database.txt");
    if (!File.is_open())
    {
        cout << "Файл открыть не удалось" << endl;
        return 0;
    }
    if (!IsFileEmpty())
    {
        while (!File.eof())
        {
            if (Count % 5 == 0)
            {
                getline(File, Str);
                Info.Name = Str;
                Count++;
            }
            if (Count % 5 == 1)
            {
                getline(File, Str);
                Info.Sex = stoi(Str);
                Count++;
            }
            if (Count % 5 == 2)
            {
                getline(File, Str);
                Info.Group = stoi(Str);
                Count++;
            }
            if (Count % 5 == 3)
            {
                getline(File, Str);
                Info.Number = stoi(Str);
                Count++;
            }
            if (Count % 5 == 4)
            {
                getline(File, Str);
                Info.Grades = stoi(Str);
                Count++;
                students.push_back(Info);
            }
        }
    }
        File.close();
}
void SaveInfo(struct Student& student)
{
    cout << "Введите полное ФИО" << endl;
    getline(cin, student.Name);
    cout << "Укажите пол: 1 - мужской, 0 - женский" << endl;
    cin >> student.Sex;
    cout << "Введите номер группы" << endl;
    cin >> student.Group;
    cout << "Введите номер в списке группы" << endl;
    cin >> student.Number;
    cout << "Введите результаты прошедшего семестра без пробелов - единой строкой (3 экзамена и 5 дифференцированных зачетов)" << endl;
    cin >> student.Grades;
}
bool FileAdd(struct Student student)
{
    fstream File;
    File.open("C:\\Users\\User\\source\\lab21\\lab21\\Database.txt", ios::app);
    if (!File.is_open())
    {
        cout << "Файл открыть не удалось\n";
        return 1;
    }
    else
    {
        
        if (!IsFileEmpty()) File << endl;
        File << student.Name << endl;
        File << student.Sex << endl;
        File << student.Group << endl;
        File << student.Number << endl;
        File << student.Grades;
        cout << endl;
    }
    File.close();
    return 0;
}
bool GetInfo()
{
    ifstream File;
    File.open("C:\\Users\\User\\source\\lab21\\lab21\\Database.txt");
    if (!File.is_open())
    {
        cout << "Не удалось открыть файл" << endl;
        return 1;
    }
    else
    {
        string Output;
        while (!File.eof())
        {
            getline(File, Output);
            cout << Output << endl;
        }
        File.close();
        return 0;
    }
}
void ChangeTheFile(vector <struct Student> students)
{
    short SizeOfArr = students.size();
    ofstream File;
    File.open("C:\\Users\\User\\source\\lab21\\lab21\\Database.txt");
    if (!File.is_open())
    {
        cout << "Не удалось открыть файл!" << endl;
    }
    else
    {
        File.close();
    }
    fstream file;
    file.open("C:\\Users\\User\\source\\lab21\\lab21\\Database.txt");
    if (!file.is_open())
    {
        cout << "Не удалось открыть файл" << endl;
    }
    else
    {
        for (short i = 0; i < SizeOfArr; i++)
        {
            if (file.tellg() == 0)
            {
                file << students[i].Name << endl;
                file << students[i].Sex << endl;
                file << students[i].Group << endl;
                file << students[i].Number << endl;
                file << students[i].Grades;
            }
            else
            {
                file << endl;
                file << students[i].Name << endl;
                file << students[i].Sex << endl;
                file << students[i].Group << endl;
                file << students[i].Number << endl;
                file << students[i].Grades;
            }
        }
        file.close();
    }
}
int AmountFirst(vector <struct Student> students)
{
    short Amount = 0;
    for (short i = 0; i < students.size(); i++)
    {
        if (students[i].Group == 5372) Amount++;
    }
    return Amount;
}
int AmountSecond(vector <struct Student> students)
{
    short Amount = 0;
    for (short i = 0; i < students.size(); i++)
    {
        if (students[i].Group == 5376) Amount++;
    }
    return Amount;
}
bool CheckIfRight(struct Student Info, vector <struct Student> students)
{
    bool Seek = true;
    for (short i = 0; i < students.size(); i++)
    {
        if (Info.Group == students[i].Group and Info.Number == students[i].Number)
        {
            Seek = false;
        }
    }
    return Seek;
}
short Mixing(vector <struct ForGrades> MedGrades, short Ex, short ExTwo)
{
    float Max = 0;
    short Ind;
    for (short i = 0; i < MedGrades.size(); i++)
    {
        if (Max < MedGrades[i].Grade and i != Ex and i != ExTwo)
        {
            Max = MedGrades[i].Grade;
            Ind = i;
        }
    }
    return Ind;
}
void Classification(vector <struct Student> students, short Grade)
{
    if (Grade == 3)
    {
        for (short i = 0; i < students.size(); i++)
        {
            bool Three = false;
            for (short j = 0; j < 8; j++)
            {
                if (to_string(students[i].Grades)[j] == '3') Three = true;
            }
            if (Three) cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
        }
    }
    if (Grade == 4)
    {
        for (short i = 0; i < students.size(); i++)
        {
            bool Four = true;
            for (short j = 0; j < 8; j++)
            {
                if (to_string(students[i].Grades)[j] == '3') Four = false;
            }
            if (Four) cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
        }
    }
    if (Grade == 5)
    {
        for (short i = 0; i < students.size(); i++)
        {
            bool Five = true;
            for (short j = 0; j < 8; j++)
            {
                if (to_string(students[i].Grades)[j] == '3' or to_string(students[i].Grades)[j] == '4') Five = false;
            }
            if (Five) cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
        }
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    short AmountOfStudents;
    vector <struct Student> students;
    struct Student Info;
    ReturnStudents(Info, students);
    short Choice = 30;
    short Change = 0;
    string FIO;
    bool Check = false;
    short GroupForChange;
    short NumberForChange;
    int GradesForChange;
    short OldGroup;
    short OldNumber;
    int OldGrades;
    short AmountForFirstGroup = 0;
    short AmountForSecondGroup = 0;
    bool ChoiceOfGroup;
    short I = 0;
    vector <struct ForGrades> MedGrades;
    struct ForGrades Information;
    int Medium;
    short IndOne, IndTwo, IndThree;
    short Male = 0, Female = 0;
    short Specifics = 0;
    short StudentNumber;
    do
    {
        for (short i = 0; i < students.size(); i++)
        {
            Medium = (to_string(students[i].Grades)[0] - '0') + (to_string(students[i].Grades)[1] - '0') + (to_string(students[i].Grades)[2] - '0') + (to_string(students[i].Grades)[3] - '0') + (to_string(students[i].Grades)[4] - '0') + (to_string(students[i].Grades)[5] - '0') + (to_string(students[i].Grades)[6] - '0') + (to_string(students[i].Grades)[7] - '0');
            Information.Grade = Medium / 8.0;
            Information.Index = i;
            MedGrades.push_back(Information);
        }
        AmountForFirstGroup = AmountFirst(students);
        AmountForSecondGroup = AmountSecond(students);
        cout << "Введите номер опции, которую хотели бы реализовать: \n1 - Создать запись о новом студенте\n2 - Внести изменение в уже имеющуюся запись\n3 - Вывести данные о всех студентах\n4 - Вывести все данные о студентах N группы\n5 - Вывести топ самых успешных студентов по среднему рейтингу за последнюю сессию\n6 - Вывести количество студентов мужского и женского пола\n7 - Вывести данные о студентах, которые не получают стипендию; учатся только на <<Хорошо>> и на <<Отлично>>; учатся только на <<Отлично>>\n8 - Вывести данные о студентах, имеющих номер k в списке\n0 - Завершить программу\n";
        cin >> Choice;
        system("cls");
        switch (Choice)
        {
            case 1:
                cout << "Введите количество учащихся, которое вы хотите ввести\nНа данный момент в группе 5372 свободны номера начиная с " << AmountForFirstGroup + 1 << " ,а в группе 5376 с " << AmountForSecondGroup + 1 << endl;
                cin >> AmountOfStudents;
                for (short i = 0; i < AmountOfStudents; i++)
                {
                    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                    SaveInfo(Info);
                    if ((to_string(Info.Grades)[0] == '3' or to_string(Info.Grades)[0] == '4' or to_string(Info.Grades)[0] == '5') and (to_string(Info.Grades)[1] == '3' or to_string(Info.Grades)[1] == '4' or to_string(Info.Grades)[1] == '5') and (to_string(Info.Grades)[2] == '3' or to_string(Info.Grades)[2] == '4' or to_string(Info.Grades)[2] == '5') and (to_string(Info.Grades)[3] == '3' or to_string(Info.Grades)[3] == '4' or to_string(Info.Grades)[3] == '5') and (to_string(Info.Grades)[4] == '3' or to_string(Info.Grades)[4] == '4' or to_string(Info.Grades)[4] == '5') and (to_string(Info.Grades)[5] == '3' or to_string(Info.Grades)[5] == '4' or to_string(Info.Grades)[5] == '5') and (to_string(Info.Grades)[6] == '3' or to_string(Info.Grades)[6] == '4' or to_string(Info.Grades)[6] == '5') and (to_string(Info.Grades)[7] == '3' or to_string(Info.Grades)[7] == '4' or to_string(Info.Grades)[7] == '5') and (CheckIfRight(Info, students)))
                    {
                        students.push_back(Info);
                        FileAdd(Info);
                        cout << "Запись о студенте была успешно добавлена" << endl;
                    }
                    else
                    {
                        if (!CheckIfRight(Info, students) and Info.Group == 5372)
                        {
                            Info.Number = AmountForFirstGroup + 1;
                            students.push_back(Info);
                            FileAdd(Info);
                            cout << "Запись была успешно создана, однако номер студента был изменен на последний в списке" << endl;
                        }
                        if (!CheckIfRight(Info, students) and Info.Group == 5376)
                        {
                            Info.Number = AmountForSecondGroup + 1;
                            students.push_back(Info);
                            FileAdd(Info);
                            cout << "Запись была успешно создана, однако номер студента был изменен на последний в списке" << endl;
                        }
                        if (CheckIfRight(Info, students))
                        {
                            cout << "Студент с подобными оценками не может быть добавлен в базу данных\nНе удалось создать запись" << endl;
                        }
                    }
                }
                system("pause");
                system("cls");
                break;
            case 2:
                cout << "Введите ФИО учащегося, чтобы изменить данные о нем/ней" << endl;
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                getline(cin, FIO);
                Check = false;
                for (short i = 0; i < students.size(); i++)
                {
                    if (students[i].Name == FIO)
                    {
                        cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
                        Check = true;
                    }
                    I = i;
                    if (Check) break;
                }
                if (Check)
                {
                    cout << "Введите параметры, которые хотели бы поменять: 1 - номер группы, 2 - номер в списке группы, 3 - результаты прошлой сессии" << endl;
                    cin >> Change;
                    if (Change == 1)
                    {
                        cout << "Введите номер группы, в которую хотели бы перевести студента" << endl;
                        cin >> GroupForChange;
                        OldGroup = students[I].Group;
                        students[I].Group = GroupForChange;
                        if (students[I].Group == 5372)
                        {
                            students[I].Number = AmountForFirstGroup + 1;
                        }
                        if (students[I].Group == 5376)
                        {
                            students[I].Number = AmountForSecondGroup + 1;
                        }
                        ChangeTheFile(students);
                    }
                    if (Change == 2)
                    {
                        cout << "Введите новый номер студента в группе" << endl;
                        cin >> NumberForChange;
                        OldNumber = students[I].Number;
                        students[I].Number = NumberForChange;
                        for (short i = 0; i < students.size(); i++)
                        {
                            if (students[i].Number == students[I].Number and students[i].Group == students[I].Group and students[I].Name != students[i].Name)
                            {
                                students[i].Number = OldNumber;
                            }
                        }
                        ChangeTheFile(students);
                    }
                    if (Change == 3)
                    {
                        cout << "Введите обновленные оценки студента за прошедшую сессию" << endl;
                        cin >> GradesForChange;
                        if ((to_string(GradesForChange)[0] == '3' or to_string(GradesForChange)[0] == '4' or to_string(GradesForChange)[0] == '5') and (to_string(GradesForChange)[1] == '3' or to_string(GradesForChange)[1] == '4' or to_string(GradesForChange)[1] == '5') and (to_string(GradesForChange)[2] == '3' or to_string(GradesForChange)[2] == '4' or to_string(GradesForChange)[2] == '5') and (to_string(GradesForChange)[3] == '3' or to_string(GradesForChange)[3] == '4' or to_string(GradesForChange)[3] == '5') and (to_string(GradesForChange)[4] == '3' or to_string(GradesForChange)[4] == '4' or to_string(GradesForChange)[4] == '5') and (to_string(GradesForChange)[5] == '3' or to_string(GradesForChange)[5] == '4' or to_string(GradesForChange)[5] == '5') and (to_string(GradesForChange)[6] == '3' or to_string(GradesForChange)[6] == '4' or to_string(GradesForChange)[6] == '5') and (to_string(GradesForChange)[7] == '3' or to_string(GradesForChange)[7] == '4' or to_string(GradesForChange)[7] == '5'))
                        {
                            students[I].Grades = GradesForChange;
                            ChangeTheFile(students);
                        }
                        else
                        {
                            cout << "Студент с подобными оценками не должен быть в списке\nНе удалось изменить оценки" << endl;
                        }
                    }
                }
                else cout << "Не удалось найти ученика с таким ФИО" << endl;
                system("pause");
                system("cls");
                break;
            case 3:
                for (short i = 0; i < students.size(); i++)
                {
                    cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
                }
                system("pause");
                system("cls");
                break;
            case 4:
                cout << "Введите номер группы, студентов которой вы хотите вывести: 1 - 5372, 0 - 5376" << endl;
                cin >> ChoiceOfGroup;
                if (ChoiceOfGroup)
                {
                    for (short i = 0; i < students.size(); i++)
                    {
                        if (students[i].Group == 5372)
                        {
                            cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
                        }
                    }
                }
                else
                {
                    for (short i = 0; i < students.size(); i++)
                    {
                        if (students[i].Group == 5376)
                        {
                            cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
                        }
                    }
                }
                system("pause");
                system("cls");
                break;
            case 5:
                IndOne = Mixing(MedGrades, -1, -2);
                cout << "Первый студент с наибольшим баллом " << MedGrades[IndOne].Grade << " это " << students[IndOne].Name << " из группы " << students[IndOne].Group << endl;
                IndTwo = Mixing(MedGrades, IndOne, -1);
                cout << "Второй студент с наибольшим баллом " << MedGrades[IndTwo].Grade << " это " << students[IndTwo].Name << " из группы " << students[IndTwo].Group << endl;
                IndThree = Mixing(MedGrades, IndOne, IndTwo);
                cout << "Третий студент с наибольшим баллом " << MedGrades[IndThree].Grade << " это " << students[IndThree].Name << " из группы " << students[IndThree].Group << endl;
                system("pause");
                system("cls");
                break;
            case 6:
                for (short i = 0; i < students.size(); i++)
                {
                    if (students[i].Sex) Male++;
                    else Female++;
                }
                cout << "Количество студентов мужского пола - " << Male << "\nКоличество студентов женского пола - " << Female << endl;
                system("pause");
                system("cls");
                break;
            case 7:
                cout << "Введите классификацию студентов, которых вы хотите вывести: 1 - студенты, не получающие стипендию; 2 - студенты, учащиеся только на \"хорошо\" и \"отлично\"; 3 - студенты, учащиеся только на \"отлично\"" << endl;
                cin >> Specifics;
                if (Specifics == 1)
                {
                    Classification(students, 3);
                }
                if (Specifics == 2)
                {
                    Classification(students, 4);
                }
                if (Specifics == 3)
                {
                    Classification(students, 5);
                }
                system("pause");
                system("cls");
                break;
            case 8:
                cout << "Введите номер, студентов под которым Вы хотите вывести" << endl;
                cin >> StudentNumber;
                for (short i = 0; i < students.size(); i++)
                {
                    if (StudentNumber == students[i].Number) cout << "ФИО: " << students[i].Name << " Пол: " << (students[i].Sex ? 'М' : 'Ж') << " Номер группы: " << students[i].Group << " Номер в списке группы: " << students[i].Number << " Результаты последней сессии: " << students[i].Grades << endl;
                }
                system("pause");
                system("cls");
                break;
        }
    } while (Choice);
    return 0;
}