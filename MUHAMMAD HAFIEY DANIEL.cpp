#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <fstream>
#include <string>
#include <sstream>
#include <windows.h> // for Sleep()
#include <conio.h>   // for _getch()
#include <vector>
#include <algorithm>
#include <ctime>
using namespace std;

// No struct used - Question data stored in parallel variables/arrays
// Helper function to set all question fields at once
void setQuestion(string &qQuestion, string &qAnswer, bool &qIsMCQ, string qOptions[], tring newQuestion, string newAnswer, bool newIsMCQ, string opt0="", string opt1="", string opt2="", string opt3="")
{
    qQuestion = newQuestion;
    qAnswer = newAnswer;
    qIsMCQ = newIsMCQ;
    qOptions[0] = opt0;
    qOptions[1] = opt1;
    qOptions[2] = opt2;
    qOptions[3] = opt3;
}

// -- helpers ------------------------------------------------------------------
bool isInstructor(const string &user);
bool isStem(const string &course);
string trim(const string &s);

// -- auth ---------------------------------------------------------------------
void loading();
void login(bool &loggingIn, string &user, bool &instrMode);
void registrStudent();
void registrInstructor();
void registrMenu();
void forgot();

// -- student menus ------------------------------------------------------------
void loggedInMenu(bool &loggingIn, string &user, bool instrMode);
void studentCourseMenu(const string &user, const string &courseName);
void practiceQuiz(const string &user, const string &courseName);

// -- instructor menus ---------------------------------------------------------
void instructorMenu(bool &loggingIn, string &user);
void instrCourseMenu(const string &user, const string &courseName);
void instrAddCourses(const string &user);
void instrRemoveCourses(const string &user);
void instrViewProfile(const string &user);
void instrAssignments(const string &user, const string &courseName);
void instrGrading(const string &user, const string &courseName);
void instrMaterials(const string &user, const string &courseName);
void instrOnlineClasses(const string &user, const string &courseName);

// -- student course sub-sections -----------------------------------------------
void studentOverview(const string &user, const string &courseName);
void studentAssignments(const string &courseName);
void studentMaterials(const string &courseName);
void studentViewInstructors(const string &courseName);
void studentGrades(const string &user, const string &courseName);
void viewStudentList(const string &courseName);
void studentViewProfile(const string &user);
void instrGradingWithLock(const string &instrUser, const string &courseName);

// -- online-class helpers (shared) --------------------------------------------
int  compareClassDate(const string &classDate);
void loadAttendance(const string &user, const string &courseName, char att[], int &cnt);
void saveAttendance(const string &user, const string &courseName, const char att[], int cnt);
void studentOnlineClasses(const string &user, const string &courseName);

// -- quiz helpers -------------------------------------------------------------
string toLower(string s);
string removeAccents(string s);
void generateRandomQuestion(const string &courseName, string &qQuestion, string &qAnswer, bool &qIsMCQ, string qOptions[]);
bool checkAnswer(string userAnswer, string correctAnswer, const string &courseName);

int main()
{
    srand((unsigned)time(0));
    bool running = true;
    bool loggingIn = false;
    bool instrMode = false;
    string user;

    loading();

    while(running)
    {
        system("cls");
        int number = 0;

        if(!loggingIn)
        {
            number = number + 1;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t\t Welcome to Our E-Learning Programme!" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            cout << "\tMenu" << endl;
            cout << "\t[" << number << "] Login" << endl;
            number = number + 1;
            cout << "\t[" << number << "] Register" << endl;
            number = number + 1;
            cout << "\t[" << number << "] Forgot Password?" << endl;
            number = number + 1;
            cout << "\t[" << number << "] Exit" << endl;
            cout << "\tEnter Your Choice: ";

            int choice;
            cin >> choice;
            cout << endl;

            switch(choice)
            {
                case 1:
                    login(loggingIn, user, instrMode);
                    break;
                    
                case 2:
                    registrMenu();
                    break;
                    
                case 3:
                    forgot();
                    break;
                    
                case 4:
                {
                    int ch;
                    system("cls");
                    number = 1;
                    cout << "\tWould you like to exit?" << endl;
                    cout << "\t[" << number << "] Yes" << endl;
                    number++;
                    cout << "\t[" << number << "] No" << endl;
                    cout << "\tEnter your choice: ";
                    cin >> ch;
                    if(ch == 1)
                    {
                        running = false;
                    }
                    break;
                }
                default:
                    cout << "\tInvalid choice! Press any key to continue..." << endl;
                    _getch();
                    break;
            }
        }
        else
        {
            loggedInMenu(loggingIn, user, instrMode);
        }
    }

    system("cls");
    cout << "\tSee you soon!\n\tClosing the program..." << endl;
    return 0;
}

void loading()
{
    system("cls");
    cout << "\n\n\t Loading... \n\n\t";
    char ch = 223;

    for(int i=0; i<=50; i++)
    {
        cout << ch;
        Sleep(50);
    }
    cout << endl;
    system("cls");
}

void login(bool &loggingIn, string &user, bool &instrMode)
{
    string pass, u, p, role;
    bool success = false;

    system("cls");
    cout << "\tEnter the following details:" << endl;
    cout << "\tUsername: ";
    cin >> user;
    cout << "\tPassword: ";
    cin >> pass;

    // database.txt stores: username password role(student/instructor)
    ifstream input("database.txt");
    
    while(input >> u >> p >> role)
    {
        if(u == user && p == pass)
        {
            success = true;
            instrMode = (role == "instructor");
            break;
        }
    }
    input.close();

    system("cls");
    
    if(success)
    {
        loggingIn = true;
        cout << "\tHello, " << user << "!\n";
        Sleep(800);
    }
    
    else
    {
        loggingIn = false;
        cout << "\tFailed to login. Please check your credentials." << endl;
        cout << "\tPress any key to return to main menu...";
        _getch();
    }
}

void registrStudent()
{
    string reguser, regpass;
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\t\tStudent Registration" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;

    cout << "\tEnter your username: ";
    cin >> reguser;
    cout << "\tEnter your password: ";
    cin >> regpass;

    ofstream reg("database.txt", ios::app);
    reg << reguser << " " << regpass << " student" << endl;
    reg.close();

    system("cls");
    cout << "\tRegistration Successful! (Student)" << endl;
    cout << "\tPress any key to return to main menu...";
    _getch();
}

void registrInstructor()
{
    string reguser, regpass;
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\t\tInstructor Registration" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;

    cout << "\tEnter your username: ";
    cin >> reguser;
    cout << "\tEnter your password: ";
    cin >> regpass;

    ofstream reg("database.txt", ios::app);
    reg << reguser << " " << regpass << " instructor" << endl;
    reg.close();

    system("cls");
    cout << "\tRegistration Successful! (Instructor)" << endl;
    cout << "\tPress any key to return to main menu...";
    _getch();
}

void registrMenu()
{
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\t\tRegister" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << "\t[1] Register as Student\n";
    cout << "\t[2] Register as Instructor\n";
    cout << "\t[3] Back\n";
    cout << "\tEnter your choice: ";
    int ch; cin >> ch;
    
    if(ch == 1)
    {
        registrStudent();
    }
    
    else if(ch == 2)
    {
        registrInstructor();
    }
}

void forgot()
{
    int ch;
    int number = 0;
    system("cls");
    cout << "\tForgotten your Password? We're here to help." << endl;
    number = number + 1;
    cout << "\t[" << number << "] Search your ID by username" << endl;
    number = number + 1;
    cout << "\t[" << number << "] Main Menu" << endl;
    cout << "\tEnter your choice: ";
    cin >> ch;

    switch(ch)
    {
        case 1:
        {
            string searchuser, su, sp;
            bool found = false;

            cout << "\tEnter your username: ";
            cin >> searchuser;

            ifstream searchu("database.txt");
            while(searchu >> su >> sp)
            {
                if(su == searchuser)
                {
                    found = true;
                    break;
                }
            }
            searchu.close();

            system("cls");
            if(found)
            {
                cout << "\tAccount Found! Your password is: " << sp << endl;
            }
            else
            {
                cout << "\tSorry, your userID is not found." << endl;
            }

            cout << "\tPress any key to return to main menu...";
            _getch();
            break;
        }
        case 2:
            break;
        default:
            cout << "\tInvalid choice! Press any key to continue...";
            _getch();
            break;
    }
}

void loggedInMenu(bool &loggingIn, string &user, bool instrMode)
{
    if(instrMode)
    {
        instructorMenu(loggingIn, user);
        return;
    }

    // -- STUDENT MENU ---------------------------------------------------------
    int number = 0;
    int choice;
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << setw(20) << "\t\t Hello, " << user << "!" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;

    cout << "\tMenu" << endl;
    number = number + 1;
    cout << "\t[" << number << "] View Courses" << endl;
    number = number + 1;
    cout << "\t[" << number << "] Add Courses" << endl;
    number = number + 1;
    cout << "\t[" << number << "] Remove Course" << endl;
    number = number + 1;
    cout << "\t[" << number << "] View Profile" << endl;
    number = number + 1;
    cout << "\t[" << number << "] Log Out" << endl;
    number = number + 1;
    cout << "\t[" << number << "] Exit" << endl;
    cout << "\tEnter Your Choice: ";
    cin >> choice;

    switch(choice)
    {
        case 1: // View Courses
        {
            int ch;
            int number = 0;
            string fileUser, course;
            bool found = false;

            string userCourses[50];
            int courseCount = 0;

            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t\t\tYour Courses" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            ifstream in("coursesdatabase.txt");

            while(in >> fileUser >> course)
            {
                if(fileUser == user)
                {
                    courseCount++;
                    userCourses[courseCount - 1] = course;
                    number = number + 1;
                    cout << "\t[" << number << "] " << course << endl;
                    found = true;
                }
            }
            in.close();

            if(!found)
            {
                cout << "\n\tYou don't have any courses yet.";
                cout << "\n\tYou can add them through [Add Course].\n\n";
            }

            number = number + 1;
            cout << "\t[" << number << "] Return to Menu\n";
            cout << "\tEnter your choice: ";
            cin >> ch;

            if(ch >= 1 && ch <= courseCount)
            {
                studentCourseMenu(user, userCourses[ch-1]);
            }

            break;
        }

        case 2: // Add courses
        {
            int ch;
            number = 0;
            system("cls");

            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t\t\tAdd Courses" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            cout << "\tChoose a category\n";
            number = number + 1;
            cout << "\t[" << number << "] Languages\n";
            number = number + 1;
            cout << "\t[" << number << "] STEM\n";
            number = number + 1;
            cout << "\t[" << number << "] Back to Menu\n";
            cout << "\tEnter your choice: ";
            cin >> ch;

            vector<string> existingCourses;
            string fileUserTemp, courseTemp;

            ifstream in("coursesdatabase.txt");
            while(in >> fileUserTemp >> courseTemp)
            {
                if(fileUserTemp == user)
                {
                    existingCourses.push_back(courseTemp);
                }
            }
            in.close();

            switch(ch)
            {
                case 1: // Languages
                {
                    system("cls");
                    number = 0;

                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    cout << setfill(' ') << setw(20) << "\t\t\tLanguage Courses" << endl;
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;

                    string languages[4] = {"English","French","German","Malay"};
                    int options[4];

                    for(int i = 0; i < 4; i++)
                    {
                        bool hasCourse = false;

                        for(int j = 0; j < existingCourses.size(); j++)
                        {
                            if(existingCourses[j] == languages[i])
                            {
                                hasCourse = true;
                                break;
                            }
                        }

                        if(!hasCourse)
                        {
                            number = number + 1;
                            cout << "\t[" << number << "] " << languages[i] << endl;
                            options[number - 1] = i;
                        }
                    }

                    if(number == 0)
                    {
                        cout << "\tYou already have all of the Language courses!\n";
                        cout << "\tPress any key to continue...\n";
                        _getch();
                        break;
                    }

                    int lang;
                    cout << "\tEnter your choice: ";
                    cin >> lang;

                    if(lang < 1 || lang > number)
                    {
                        cout << "\tInvalid choice!\n";
                        cout << "\tPress any key to continue...\n";
                        _getch();
                        break;
                    }

                    ofstream out("coursesdatabase.txt", ios::app);
                    out << user << " " << languages[options[lang - 1]] << endl;
                    out.close();

                    cout << "\tCourse added successfully.\n";
                    cout << "\tPress any key to continue...\n";
                    _getch();
                    break;
                }

                case 2: // STEM
                {
                    system("cls");
                    number = 0;

                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    cout << setfill(' ') << setw(20) << "\t\t\tSTEM Courses" << endl;
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;

                    string stem[4] = {"Mathematics","Physics","Chemistry","ComputerScience"};
                    int options[4];

                    for(int i = 0; i < 4; i++)
                    {
                        bool hasCourse = false;

                        for(int j = 0; j < existingCourses.size(); j++)
                        {
                            if(existingCourses[j] == stem[i])
                            {
                                hasCourse = true;
                                break;
                            }
                        }

                        if(!hasCourse)
                        {
                            number = number + 1;
                            cout << "\t[" << number << "] " << stem[i] << endl;
                            options[number - 1] = i;
                        }
                    }

                    if(number == 0)
                    {
                        cout << "\tYou already have all of the STEM courses!\n";
                        cout << "\tPress any key to continue...\n";
                        _getch();
                        break;
                    }

                    int stemChoice;
                    cout << "\tEnter your choice: ";
                    cin >> stemChoice;

                    if(stemChoice < 1 || stemChoice > number)
                    {
                        cout << "\tInvalid choice.\n";
                        cout << "\tPress any key to continue...\n";
                        _getch();
                        break;
                    }

                    ofstream out("coursesdatabase.txt", ios::app);
                    out << user << " " << stem[options[stemChoice - 1]] << endl;
                    out.close();

                    cout << "\tCourse added successfully.\n";
                    cout << "\tPress any key to continue...\n";
                    _getch();
                    break;
                }

                case 3:
                    break;
            }

            break;
        }

        case 3: // Remove courses
        {
            ifstream in("coursesdatabase.txt");

            if(!in)
            {
                cout << "\tNo courses found.\n";
                _getch();
                break;
            }

            string fileUser, course;
            string userCourses[10];
            int count = 0;
            int number = 0;

            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t\t\tRemove Courses" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << "\tYour Courses:\n";

            while(in >> fileUser >> course)
            {
                if(fileUser == user)
                {
                    userCourses[count] = course;
                    count = count + 1;
                    number = number + 1;
                    cout << "\t[" << number << "] " << course << endl;
                }
            }
            in.close();

            if(count == 0)
            {
                cout << "\tYou have no courses to remove.\n";
                cout << "\tPress any key to continue...\n";
                _getch();
                break;
            }

            int choice;
            cout << "\tEnter course number to remove: ";
            cin >> choice;

            if(choice < 1 || choice > count)
            {
                cout << "\tInvalid choice.\n";
                cout << "\tPress any key to continue...\n";
                _getch();
                break;
            }

            number = 0;
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t\t\tRemove Courses" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            cout << "\tAre you sure you want to remove: ";
            cout << userCourses[choice - 1] << "?\n" ;
            number = number + 1;
            cout << "\t[" << number << "] Yes\n";
            number = number + 1;
            cout << "\t[" << number << "] No\n";
            cout << "\tEnter your choice: ";
            int confirm;
            cin >> confirm;

            if(confirm != 1)
            {
                break;
            }

            ifstream read("coursesdatabase.txt");
            ofstream temp("temp.txt");

            while(read >> fileUser >> course)
            {
                if(!(fileUser == user && course == userCourses[choice - 1]))
                {
                    temp << fileUser << " " << course << endl;
                }
            }

            read.close();
            temp.close();

            remove("coursesdatabase.txt");
            rename("temp.txt", "coursesdatabase.txt");

            cout << "\tCourse removed successfully.\n";
            cout << "\tPress any key to continue...\n";
            _getch();
            break;
        }

        case 4: // View Profile
        {
            studentViewProfile(user);
            break;
        }

        case 5: // Log Out
        {
            int ch;
            number = 0;
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t\tLog Out" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << "\tWould you like to log out?" << endl;
            number = number + 1;
            cout << "\t[" << number << "] Yes" << endl;
            number = number + 1;
            cout << "\t[" << number << "] No" << endl;
            cout << "\tEnter your choice: ";
            cin >> ch;
            if(ch == 1)
            {
                loggingIn = false;
                system("cls");
                cout << "\tYou have successfully logged out.\n";
                cout << "\tPress any key to return to main menu...";
                _getch();
            }
            break;
        }

        case 6: // Exit
        {
            int ch;
            number = 0;
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t\t\tExit" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            if(loggingIn == true)
            {
                cout << "\tWould you like to exit? You'll need to relog in" << endl;
            }
            else
            {
                cout << "\tWould you like to exit?" << endl;
            }
            number = number + 1;
            cout << "\t[" << number << "] Yes" << endl;
            number = number + 1;
            cout << "\t[" << number << "] No" << endl;
            cout << "\tEnter your choice: ";
            cin >> ch;
            if(ch == 1)
            {
                system("cls");
                cout << "\tSee you soon!" << endl;
                cout << "\tClosing the programme..." << endl;
                exit(0);
            }
            break;
        }

        default:
            cout << "\tInvalid choice! Press any key to continue...";
            _getch();
            break;
    }
}

void studentCourseMenu(const string &user, const string &courseName)
{
    int choice;
    
    while(true)
    {
        int number = 0;
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << setw(20) << "\t" << courseName << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;

        number = number + 1;
        cout << "\t[" << number << "] Overview\n";
        number = number + 1;
        cout << "\t[" << number << "] Practice\n";
        number = number + 1;
        cout << "\t[" << number << "] Progress\n";
        number = number + 1;
        cout << "\t[" << number << "] Online Classes\n";
        number++;
        cout << "\t[" << number << "] Return to Courses\n";
        cout << "\tEnter your choice: ";
        cin >> choice;

        system("cls");

        switch(choice)
        {
            case 1: // Overview (new expanded sub-menu)
            {
                studentOverview(user, courseName);
                break;
            }
            
            case 2: // Practice
            {
                practiceQuiz(user, courseName);
                break;
            }
            
            case 3: // Progress
            {
                cout << "\t" << setfill('*') << setw(50) << " " << endl;
                cout << setfill(' ') << setw(20) << "\tProgress for " << courseName << endl;
                cout << "\t" << setfill('*') << setw(50) << " " << endl;

                string filename = "progress_" + user + "_" + courseName + ".txt";
                ifstream in(filename.c_str());

                int correct = 0, wrong = 0;

                if(in.is_open() && in >> correct >> wrong)
                {
                    cout << "\n\tCorrect Answers: " << correct << endl;
                    cout << "\tWrong Answers: " << wrong << endl;
                    int total = correct + wrong;
                    
                    if(total > 0)
                    {
                        double percentage = (correct * 100.0) / total;
                        cout << "\tAccuracy: " << fixed << setprecision(1) << percentage << "%" << endl;
                    }
                    in.close();
                }
                
                else
                {
                    cout << "\n\tNo progress data available yet.\n";
                    cout << "\tComplete a practice quiz to see your progress!\n";
                    if(in.is_open())
                    {
                        in.close();
                    }
                }

                cout << "\n\tPress any key to continue...";
                _getch();
                break;
            }
            
            case 4: // Online Classes
            {
                studentOnlineClasses(user, courseName);
                break;
            }
            
            case 5: // Return
            {
                return;
            }
            
            default:
            {
                cout << "\tInvalid choice! Press any key to return...";
                _getch();
                break;
            }
        }
    }
}

string toLower(string s)
{
    for (int i = 0; i < (int)s.size(); i++)
    {
        s[i] = tolower(s[i]);
    }
    return s;
}

string removeAccents(string s)
{
    string res = "";
    for (int i = 0; i < (int)s.size(); i++)
    {
        switch ((unsigned char)s[i])
        {
            case 195:
                i++;
                break;
                
            default:
                res += s[i];
                break;
        }
    }
    return res;
}

bool checkAnswer(string userAnswer, string correctAnswer, const string &courseName)
{
    // For language courses, ignore case
    bool caseSensitive = false;
    if(courseName == "English" || courseName == "French" ||
       courseName == "German" || courseName == "Malay")
    {
        userAnswer = toLower(userAnswer);
        correctAnswer = toLower(correctAnswer);
    }

    return userAnswer == correctAnswer;
}

void generateRandomQuestion(const string &courseName, string &qQuestion, string &qAnswer, bool &qIsMCQ, string qOptions[])
{
    int questionType = rand() % 2; // 0 = MCQ, 1 = Fill in blank
    qIsMCQ = (questionType == 0);

    if(courseName == "English")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0:
                    qQuestion = "Synonym of 'big'?";
                    qOptions[0]="Small"; 
					qOptions[1]="Large"; 
					qOptions[2]="Tiny"; qOptions[3]="Short";
                    qAnswer = "2"; 
					break;
                case 1:
                    qQuestion = "Antonym of 'happy'?";
                    qOptions[0]="Sad"; 
					qOptions[1]="Joyful"; 
					qOptions[2]="Glad"; 
					qOptions[3]="Cheerful";
                    qAnswer = "1"; 
					break;
                case 2:
                    qQuestion = "Which is a noun?";
                    qOptions[0]="Run"; 
					qOptions[1]="Apple"; 
					qOptions[2]="Blue"; 
					qOptions[3]="Quickly";
                    qAnswer = "2"; 
					break;
                case 3:
                    qQuestion = "What is a pronoun?";
                    qOptions[0]="He"; 
					qOptions[1]="Dog"; 
					qOptions[2]="Run"; 
					qOptions[3]="Blue";
                    qAnswer = "1"; 
					break;
                case 4:
                    qQuestion = "Which is plural?";
                    qOptions[0]="Cat"; 
					qOptions[1]="Cats"; 
					qOptions[2]="Mouse"; 
					qOptions[3]="Dog";
                    qAnswer = "2"; break;
                case 5:
                    qQuestion = "What is a verb?";
                    qOptions[0]="Jump"; 
					qOptions[1]="Ball"; 
					qOptions[2]="Red"; 
					qOptions[3]="Happy";
                    qAnswer = "1"; 
					break;
                case 6:
                    qQuestion = "Synonym of 'small'?";
                    qOptions[0]="Big"; qOptions[1]="Huge"; qOptions[2]="Tiny"; qOptions[3]="Large";
                    qAnswer = "3"; break;
                case 7:
                    qQuestion = "Antonym of 'fast'?";
                    qOptions[0]="Quick"; qOptions[1]="Slow"; qOptions[2]="Swift"; qOptions[3]="Rapid";
                    qAnswer = "2"; break;
                case 8:
                    qQuestion = "Which is an adjective?";
                    qOptions[0]="Run"; qOptions[1]="Beautiful"; qOptions[2]="Dog"; qOptions[3]="Quickly";
                    qAnswer = "2"; break;
                case 9:
                    qQuestion = "What is an adverb?";
                    qOptions[0]="Slowly"; qOptions[1]="Cat"; qOptions[2]="Blue"; qOptions[3]="Book";
                    qAnswer = "1"; break;
            }
        }
        
        else
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion = "Past tense of 'eat'?"; 
					qAnswer = "ate"; 
					break;
				    
                case 1: 
				    qQuestion = "She ___ to school. (go/goes)"; 
					qAnswer = "goes"; 
					break;
				    
                case 2: 
				    qQuestion = "What article goes before 'apple'? (a/an)"; 
					qAnswer = "an"; 
					break;
				    
                case 3: 
				    qQuestion = "I ___ a book yesterday. (read - past tense)"; 
					qAnswer = "read"; 
					break;
				    
                case 4: 
				    qQuestion = "Opposite of 'hot'?"; 
					qAnswer = "cold"; 
					break;
				    
                case 5: 
				    qQuestion = "Past tense of 'go'?"; 
					qAnswer = "went"; 
					break;
				    
                case 6: 
				    qQuestion = "Plural of 'child'?"; 
					qAnswer = "children"; 
					break;
				    
                case 7: 
				    qQuestion = "Past tense of 'run'?"; 
					qAnswer = "ran"; 
					break;
				    
                case 8: 
				    qQuestion = "What article goes before 'hour'? (a/an)"; 
					qAnswer = "an"; 
					break;
				    
                case 9: 
				    qQuestion = "Opposite of 'good'?"; 
					qAnswer = "bad"; 
					break;
            }
        }
    }
    
    else if(courseName == "French")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="Bonjour means?";
                    qOptions[0]="Hello"; 
					qOptions[1]="Goodbye"; 
					qOptions[2]="Thanks"; 
					qOptions[3]="Please";
                    qAnswer ="1"; 
					break;
                    
                case 1: 
				    qQuestion ="Merci means?";
                    qOptions[0]="Please"; 
					qOptions[1]="Thanks"; 
					qOptions[2]="Yes"; 
					qOptions[3]="No";
                    qAnswer ="2"; 
					break;
                    
                case 2: 
				    qQuestion ="Oui means?";
                    qOptions[0]="No"; 
					qOptions[1]="Yes"; 
					qOptions[2]="Maybe"; 
					qOptions[3]="Later";
                    qAnswer ="2"; 
					break;
                    
                case 3: 
				    qQuestion ="Chat means?";
                    qOptions[0]="Dog"; 
					qOptions[1]="Cat"; 
					qOptions[2]="Mouse"; 
					qOptions[3]="Bird";
                    qAnswer ="2"; 
					break;
                    
                case 4: 
				    qQuestion ="Chien means?";
                    qOptions[0]="Dog"; 
					qOptions[1]="Cat"; 
					qOptions[2]="Mouse"; 
					qOptions[3]="Bird";
                    qAnswer ="1"; 
					break;
                    
                case 5: 
				    qQuestion ="Bonne nuit means?";
                    qOptions[0]="Good morning"; 
					qOptions[1]="Good night"; 
					qOptions[2]="Good day"; 
					qOptions[3]="Goodbye";
                    qAnswer ="2"; 
					break;
                    
                case 6: 
				    qQuestion ="S'il vous plait means?";
                    qOptions[0]="Thank you"; 
					qOptions[1]="Please"; 
					qOptions[2]="Excuse me"; 
					qOptions[3]="Sorry";
                    qAnswer ="2"; 
					break;
                    
                case 7: 
				    qQuestion ="Comment allez-vous means?";
                    qOptions[0]="How are you"; 
					qOptions[1]="Where are you"; 
					qOptions[2]="What is it"; 
					qOptions[3]="Who are you";
                    qAnswer ="1"; 
					break;
                    
                case 8: 
				    qQuestion ="Je t'aime means?";
                    qOptions[0]="I hate you"; 
					qOptions[1]="I like you"; 
					qOptions[2]="I love you"; 
					qOptions[3]="I need you";
                    qAnswer ="3"; 
					break;
                    
                case 9: 
				    qQuestion ="Maison means?";
                    qOptions[0]="House"; 
					qOptions[1]="Car"; 
					qOptions[2]="Tree";
					qOptions[3]="Water";
                    qAnswer ="1"; 
					break;
            }
        }
        
        else
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="What is 'goodbye' in French?"; 
					qAnswer ="au revoir"; 
					break;
				
                case 1: 
				    qQuestion ="How do you say 'no' in French?"; 
					qAnswer ="non"; 
					break;
				
                case 2: 
				    qQuestion ="What does 'bonsoir' mean?"; 
					qAnswer ="good evening"; 
					break;
				
                case 3: 
				    qQuestion ="What is 'hi' (informal) in French?"; 
					qAnswer ="salut"; 
					break;
				
                case 4: 
				    qQuestion ="'Thank you very much' in French?"; 
					qAnswer ="merci beaucoup"; 
					break;
				
                case 5: 
				    qQuestion ="What is 'water' in French?"; 
					qAnswer ="eau"; 
					break;
				
                case 6: 
				    qQuestion ="What is 'friend' in French?"; 
					qAnswer ="ami"; 
					break;
				
                case 7: 
				    qQuestion ="What does '?a va' mean?"; 
					qAnswer ="how are you"; 
					break;
				
                case 8: 
				    qQuestion ="What is 'good morning' in French?"; 
					qAnswer ="bonjour"; 
					break;
				
                case 9: 
				    qQuestion ="What is 'yes' in French?"; 
					qAnswer ="oui"; 
					break;
            }
        }
    }
    
    else if(courseName == "German")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="Hallo means?";
                    qOptions[0]="Hello"; 
					qOptions[1]="Bye"; 
					qOptions[2]="Thanks"; 
					qOptions[3]="Sorry";
                    qAnswer ="1"; 
					break;
                    
                case 1: 
				    qQuestion ="Danke means?";
                    qOptions[0]="Sorry";
					qOptions[1]="Thanks"; 
					qOptions[2]="Please"; 
					qOptions[3]="Hello";
                    qAnswer ="2"; 
					break;
                    
                case 2: 
				    qQuestion ="Ja means?";
                    qOptions[0]="No"; 
					qOptions[1]="Yes"; 
					qOptions[2]="Maybe"; 
					qOptions[3]="Later";
                    qAnswer ="2"; 
					break;
                    
                case 3:
				    qQuestion ="Hund means?";
                    qOptions[0]="Cat"; 
					qOptions[1]="Dog"; 
					qOptions[2]="Bird"; 
					qOptions[3]="Fish";
                    qAnswer ="2"; 
					break;
                    
                case 4: 
				    qQuestion ="Katze means?";
                    qOptions[0]="Dog"; 
					qOptions[1]="Cat"; 
					qOptions[2]="Mouse"; 
					qOptions[3]="Bird";
                    qAnswer ="2"; 
					break;
                    
                case 5: 
				    qQuestion ="Guten Nacht means?";
                    qOptions[0]="Good morning"; 
					qOptions[1]="Good day"; 
					qOptions[2]="Good night"; 
					qOptions[3]="Goodbye";
                    qAnswer ="3"; 
					break;
                    
                case 6: 
				    qQuestion ="Wie geht's means?";
                    qOptions[0]="How are you"; 
					qOptions[1]="Where is it"; 
					qOptions[2]="What time"; 
					qOptions[3]="Who are you";
                    qAnswer ="1"; 
					break;
                    
                case 7: 
				    qQuestion ="Wasser means?";
                    qOptions[0]="Fire"; 
					qOptions[1]="Water"; 
					qOptions[2]="Air"; 
					qOptions[3]="Earth";
                    qAnswer ="2"; 
					break;
                    
                case 8: 
				    qQuestion ="Haus means?";
                    qOptions[0]="Car"; 
					qOptions[1]="House"; 
					qOptions[2]="Tree"; 
					qOptions[3]="Book";
                    qAnswer ="2"; 
					break;
                    
                case 9: 
				    qQuestion ="Tschuss means?";
                    qOptions[0]="Hello"; 
					qOptions[1]="Bye"; 
					qOptions[2]="Thanks"; 
					qOptions[3]="Please";
                    qAnswer ="2"; 
					break;
            }
        }
        
        else
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="What is 'no' in German?"; 
					qAnswer ="nein"; 
					break;
				
                case 1: 
				    qQuestion ="How do you say 'please' in German?"; 
					qAnswer ="bitte"; 
					break;
				
                case 2: 
				    qQuestion ="What does 'guten morgen' mean?"; 
					qAnswer ="good morning"; 
					break;
				
                case 3: 
				    qQuestion ="What is 'goodbye' (formal) in German?"; 
					qAnswer ="auf wiedersehen"; 
					break;
				
                case 4: 
				    qQuestion ="What does 'ich' mean?"; 
					qAnswer ="i"; 
					break;
				
                case 5: 
				    qQuestion ="What is 'friend' in German?"; 
					qAnswer ="freund"; 
					break;
				
                case 6: 
				    qQuestion ="What does 'danke schon' mean?"; 
					qAnswer ="thank you"; 
					break;
				
                case 7: 
				    qQuestion ="What is 'yes' in German?"; 
					qAnswer ="ja"; 
					break;
				
                case 8: 
				    qQuestion ="What does 'sprechen' mean?"; 
					qAnswer ="speak"; 
					break;
				
                case 9: 
				    qQuestion ="What is 'book' in German?"; 
					qAnswer ="buch"; 
					break;
            }
        }
    }
    
    else if(courseName == "Malay")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="Apa maksud 'makan'?";
                    qOptions[0]="Drink"; 
					qOptions[1]="Eat"; 
					qOptions[2]="Sleep"; 
					qOptions[3]="Run";
                    qAnswer ="2"; 
					break;
                    
                case 1: 
				    qQuestion ="Saya means?";
                    qOptions[0]="You"; 
					qOptions[1]="He"; 
					qOptions[2]="I"; 
					qOptions[3]="They";
                    qAnswer ="3"; 
					break;
                    
                case 2: 
				    qQuestion ="Kucing means?";
                    qOptions[0]="Dog"; 
					qOptions[1]="Cat"; 
					qOptions[2]="Bird"; 
					qOptions[3]="Fish";
                    qAnswer ="2"; 
					break;
                    
                case 3: 
				    qQuestion ="Minum means?";
                    qOptions[0]="Eat"; 
					qOptions[1]="Drink"; 
					qOptions[2]="Sleep"; 
					qOptions[3]="Walk";
                    qAnswer ="2"; 
					break;
                    
                case 4: 
				    qQuestion ="Buku means?";
                    qOptions[0]="Pen"; 
					qOptions[1]="Book"; 
					qOptions[2]="Bag"; 
					qOptions[3]="Table";
                    qAnswer ="2"; 
					break;
                    
                case 5: 
				    qQuestion ="Tidur means?";
                    qOptions[0]="Eat"; 
					qOptions[1]="Drink"; 
					qOptions[2]="Sleep"; 
					qOptions[3]="Walk";
                    qAnswer ="3"; 
					break;
                    
                case 6: 
				    qQuestion ="Rumah means?";
                    qOptions[0]="House"; 
					qOptions[1]="Car"; 
					qOptions[2]="Tree"; 
					qOptions[3]="Water";
                    qAnswer ="1"; 
					break;
                    
                case 7: 
				    qQuestion ="Kereta means?";
                    qOptions[0]="House"; 
					qOptions[1]="Car"; 
					qOptions[2]="Bike"; 
					qOptions[3]="Bus";
                    qAnswer ="2"; 
					break;
                    
                case 8: 
				    qQuestion ="Apa khabar means?";
                    qOptions[0]="How are you"; 
					qOptions[1]="Where are you"; 
					qOptions[2]="What is it"; 
					qOptions[3]="Who are you";
                    qAnswer ="1"; 
					break;
                    
                case 9: 
				    qQuestion ="Anjing means?";
                    qOptions[0]="Cat"; 
					qOptions[1]="Dog";
					qOptions[2]="Bird"; 
					qOptions[3]="Fish";
                    qAnswer ="2"; 
					break;
            }
        }
        
        else
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="What does 'selamat pagi' mean?"; 
					qAnswer ="good morning"; 
					break;
				    
                case 1: 
				    qQuestion ="What is 'thank you' in Malay?"; 
					qAnswer ="terima kasih"; 
					break;
				    
                case 2: 
				    qQuestion ="What does 'sekolah' mean?"; 
					qAnswer ="school"; 
					break;
				    
                case 3: 
				    qQuestion ="What is 'go' in Malay?"; 
					qAnswer ="pergi"; 
					break;
				    
                case 4: 
				    qQuestion ="What does 'air' mean?"; 
					qAnswer ="water"; 
					break;
				    
                case 5: 
				    qQuestion ="What is 'come' in Malay?";
					qAnswer ="datang"; 
					break;
				    
                case 6: 
				    qQuestion ="What does 'makan' mean?"; 
					qAnswer ="eat"; 
					break;
				    
                case 7: 
				    qQuestion ="What is 'hello' in Malay?"; 
					qAnswer ="hello"; 
					break;
				    
                case 8: 
				    qQuestion ="What does 'nama' mean?"; 
					qAnswer ="name"; 
					break;
				    
                case 9: 
				    qQuestion ="What is 'friend' in Malay?"; 
					qAnswer ="kawan"; 
					break;
            }
        }
    }
    
    else if(courseName == "Mathematics")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 15;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="2 + 2 = ?";
                    qOptions[0]="3"; 
					qOptions[1]="4"; 
					qOptions[2]="5"; qOptions[3]="6";
                    qAnswer ="2"; 
					break;
                    
                case 1: 
				    qQuestion ="5 * 3 = ?";
                    qOptions[0]="15"; 
					qOptions[1]="10"; 
					qOptions[2]="8"; 
					qOptions[3]="12";
                    qAnswer ="1"; 
					break;
                    
                case 2: 
				    qQuestion ="10 / 2 = ?";
                    qOptions[0]="2"; 
					qOptions[1]="5"; 
					qOptions[2]="4"; 
					qOptions[3]="6";
                    qAnswer ="2"; 
					break;
                    
                case 3: 
				    qQuestion ="Square of 4?";
                    qOptions[0]="8"; 
					qOptions[1]="12"; 
					qOptions[2]="16"; 
					qOptions[3]="20";
                    qAnswer ="3"; 
					break;
                    
                case 4: 
				    qQuestion ="9 * 2 = ?";
                    qOptions[0]="18"; 
					qOptions[1]="16"; 
					qOptions[2]="20"; 
					qOptions[3]="14";
                    qAnswer ="1"; 
					break;
                    
                case 5: 
				    qQuestion ="12 - 5 = ?";
                    qOptions[0]="6"; 
					qOptions[1]="7"; 
					qOptions[2]="8"; 
					qOptions[3]="9";
                    qAnswer ="2"; 
					break;
                    
                case 6: 
				    qQuestion ="6 * 7 = ?";
                    qOptions[0]="42"; 
					qOptions[1]="48"; 
					qOptions[2]="36"; 
					qOptions[3]="40";
                    qAnswer ="1"; 
					break;
                    
                case 7: 
				    qQuestion ="20 / 4 = ?";
                    qOptions[0]="4"; 
					qOptions[1]="5"; 
					qOptions[2]="6"; 
					qOptions[3]="7";
                    qAnswer ="2"; 
					break;
                    
                case 8: 
				    qQuestion ="3 + 8 = ?";
                    qOptions[0]="10"; 
					qOptions[1]="11"; 
					qOptions[2]="12"; 
					qOptions[3]="13";
                    qAnswer ="2"; 
					break;
                    
                case 9: 
				    qQuestion ="8 * 8 = ?";
                    qOptions[0]="56"; 
					qOptions[1]="64"; 
					qOptions[2]="72"; 
					qOptions[3]="80";
                    qAnswer ="2"; 
					break;
                    
                case 10: 
				    qQuestion ="15 - 9 = ?";
                    qOptions[0]="5"; 
					qOptions[1]="6"; 
					qOptions[2]="7"; 
					qOptions[3]="8";
                    qAnswer ="2"; 
					break;
                    
                case 11: 
				    qQuestion ="4 * 9 = ?";
                    qOptions[0]="32"; 
					qOptions[1]="36"; 
					qOptions[2]="40"; 
					qOptions[3]="45";
                    qAnswer ="2"; 
					break;
                    
                case 12: 
				    qQuestion ="25 / 5 = ?";
                    qOptions[0]="4"; 
					qOptions[1]="5"; 
					qOptions[2]="6"; 
					qOptions[3]="7";
                    qAnswer ="2"; 
					break;
                    
                case 13: 
				    qQuestion ="7 + 9 = ?";
                    qOptions[0]="14"; 
					qOptions[1]="15"; 
					qOptions[2]="16"; 
					qOptions[3]="17";
                    qAnswer ="3"; 
					break;
                    
                case 14: 
				    qQuestion ="Square of 5?";
                    qOptions[0]="20"; 
					qOptions[1]="25"; 
					qOptions[2]="30"; 
					qOptions[3]="35";
                    qAnswer ="2"; 
					break;
            }
        }
        
        else
        {
            int qNum = rand() % 15;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="What is 7 - 3?"; 
					qAnswer ="4"; 
					break;
				    
                case 1: 
				    qQuestion ="What is the square root of 16?"; 
					qAnswer ="4"; 
					break;
				    
                case 2: 
				    qQuestion ="What is 3 to the power of 2? (3^2)"; 
					qAnswer ="9"; 
					break;
				    
                case 3: 
				    qQuestion ="What is 15 divided by 5?"; 
					qAnswer ="3"; 
					break;
				    
                case 4: 
				    qQuestion ="What is 6 + 7?"; 
					qAnswer ="13"; 
					break;
				    
                case 5: 
				    qQuestion ="What is 8 * 6?"; 
					qAnswer ="48"; 
					break;
				    
                case 6: 
				    qQuestion ="What is 18 - 9?"; 
					qAnswer ="9"; 
					break;
				    
                case 7: 
				    qQuestion ="What is 12 / 3?"; 
					qAnswer ="4"; 
					break;
				    
                case 8: 
				    qQuestion ="What is 5 + 8?"; 
					qAnswer ="13"; 
					break;
				    
                case 9: 
				    qQuestion ="What is the square root of 25?"; 
					qAnswer ="5"; 
					break;
				    
                case 10: 
			    	qQuestion ="What is 7 * 8?"; 
					qAnswer ="56"; 
					break;
			    	
                case 11: 
				    qQuestion ="What is 20 - 12?"; 
					qAnswer ="8"; 
					break;
				    
                case 12: 
				    qQuestion ="What is 36 / 6?"; 
					qAnswer ="6"; 
					break;
				    
                case 13: 
				    qQuestion ="What is 4 to the power of 2? (4^2)"; 
					qAnswer ="16"; 
					break;
				    
                case 14: 
				    qQuestion ="What is 9 + 11?"; 
					qAnswer ="20"; 
					break;
            }
        }
    }
    
    else if(courseName == "Physics")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="Unit of force?";
                    qOptions[0]="Newton"; 
					qOptions[1]="Joule"; 
					qOptions[2]="Watt"; 
					qOptions[3]="Pascal";
                    qAnswer ="1"; 
					break;
                    
                case 1: 
				    qQuestion ="Speed formula?";
                    qOptions[0]="d/t"; 
					qOptions[1]="t/d"; 
					qOptions[2]="m*a"; 
					qOptions[3]="F*d";
                    qAnswer ="1"; break;
                    
                case 2: 
				    qQuestion ="Unit of energy?";
                    qOptions[0]="Newton"; 
					qOptions[1]="Joule"; 
					qOptions[2]="Watt"; 
					qOptions[3]="Volt";
                    qAnswer ="2"; 
					break;
                    
                case 3: 
				    qQuestion ="Unit of pressure?";
                    qOptions[0]="Pascal"; 
					qOptions[1]="Newton"; 
					qOptions[2]="Joule"; 
					qOptions[3]="Volt";
                    qAnswer ="1"; 
					break;
                    
                case 4: 
				    qQuestion ="Momentum formula?";
                    qOptions[0]="m*v"; 
					qOptions[1]="F*d"; 
					qOptions[2]="P=IV"; 
					qOptions[3]="E=mc^2";
                    qAnswer ="1"; 
					break;
                    
                case 5: 
				    qQuestion ="Unit of power?";
                    qOptions[0]="Newton"; 
					qOptions[1]="Joule"; 
					qOptions[2]="Watt"; 
					qOptions[3]="Pascal";
                    qAnswer ="3"; 
					break;
                    
                case 6: 
				    qQuestion ="Newton's 2nd law?";
                    qOptions[0]="F=ma"; 
					qOptions[1]="E=mc^2"; 
					qOptions[2]="P=IV"; 
					qOptions[3]="V=IR";
                    qAnswer ="1"; 
					break;
                    
                case 7: 
				    qQuestion ="Unit of charge?";
                    qOptions[0]="Volt"; 
					qOptions[1]="Ampere"; 
					qOptions[2]="Coulomb"; 
					qOptions[3]="Ohm";
                    qAnswer ="3"; 
					break;
                    
                case 8: 
				    qQuestion ="Kinetic energy formula?";
                    qOptions[0]="mgh"; 
					qOptions[1]="1/2mv^2"; 
					qOptions[2]="F*d"; 
					qOptions[3]="m*a";
                    qAnswer ="2"; 
					break;
                    
                case 9: 
				    qQuestion ="Unit of frequency?";
                    qOptions[0]="Hertz"; 
					qOptions[1]="Newton"; 
					qOptions[2]="Joule"; 
					qOptions[3]="Watt";
                    qAnswer ="1"; break;
            }
        }
        
        else
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0:
				    qQuestion ="What is gravity on Earth? (format: 9.8)"; 
					qAnswer ="9.8"; 
					break;
                case 1: 
				    qQuestion ="What is Ohm's Law formula? (format: V=IR)"; 
					qAnswer ="v=ir"; 
					break;
				    
                case 2: 
				    qQuestion ="What symbol represents acceleration?"; 
					qAnswer ="a"; 
					break;
                
                case 3: 
				    qQuestion ="What is the work formula? (format: F*d)"; 
					qAnswer ="f*d"; 
					break;
                
                case 4: 
				    qQuestion ="Speed of light is 3x10^ how many m/s? (power only)"; 
					qAnswer ="8"; 
					break;
                
                case 5: 
				    qQuestion ="What does 'F' stand for in F=ma?"; 
					qAnswer ="force"; 
					break;
                
                case 6: 
				    qQuestion ="What is the unit of velocity? (m/s or km/h)"; 
					qAnswer ="m/s"; 
					break;
                
                case 7: 
				    qQuestion ="What does PE stand for? (2 words)"; 
					qAnswer ="potential energy"; 
					break;
                
                case 8: 
				    qQuestion ="What does KE stand for? (2 words)"; 
					qAnswer ="kinetic energy"; 
					break;
                
                case 9: 
				    qQuestion ="Symbol for mass?"; 
					qAnswer ="m"; 
					break;
            }
        }
    }
    
    else if(courseName == "Chemistry")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="H2O is?";
                    qOptions[0]="Oxygen"; 
					qOptions[1]="Hydrogen"; 
					qOptions[2]="Water"; 
					qOptions[3]="Salt";
                    qAnswer ="3"; 
					break;
                    
                case 1: 
				    qQuestion ="pH of neutral?";
                    qOptions[0]="7"; 
					qOptions[1]="0"; 
					qOptions[2]="14"; 
					qOptions[3]="1";
                    qAnswer ="1"; 
					break;
                    
                case 2: 
				    qQuestion ="NaCl is?";
                    qOptions[0]="Sugar"; 
					qOptions[1]="Salt"; 
					qOptions[2]="Water"; 
					qOptions[3]="Acid";
                    qAnswer ="2"; 
					break;
                    
                case 3: 
				    qQuestion ="Gas symbol?";
                    qOptions[0]="(s)"; 
					qOptions[1]="(l)"; 
					qOptions[2]="(g)"; 
					qOptions[3]="(aq)";
                    qAnswer ="3"; 
					break;
                    
                case 4: 
				    qQuestion ="O2 is?";
                    qOptions[0]="Carbon"; 
					qOptions[1]="Oxygen"; 
					qOptions[2]="Hydrogen"; 
					qOptions[3]="Nitrogen";
                    qAnswer ="2"; 
					break;
                    
                case 5: 
				    qQuestion ="CO2 is?";
                    qOptions[0]="Carbon Dioxide"; 
					qOptions[1]="Carbon Monoxide"; 
					qOptions[2]="Oxygen"; 
					qOptions[3]="Water";
                    qAnswer ="1"; 
					break;
                    
                case 6: 
				    qQuestion ="Symbol for Gold?";
                    qOptions[0]="Go"; 
					qOptions[1]="Gd"; 
					qOptions[2]="Au"; 
					qOptions[3]="Ag";
                    qAnswer ="3"; 
					break;
                    
                case 7: 
				    qQuestion ="Symbol for Silver?";
                    qOptions[0]="Si"; 
					qOptions[1]="Ag"; 
					qOptions[2]="S"; 
					qOptions[3]="Sv";
                    qAnswer ="2"; 
					break;
                    
                case 8: 
				    qQuestion ="H is symbol for?";
                    qOptions[0]="Helium"; 
					qOptions[1]="Hydrogen"; 
					qOptions[2]="Hafnium"; 
					qOptions[3]="Holmium";
                    qAnswer ="2"; 
					break;
                    
                case 9: 
				    qQuestion ="C is symbol for?";
                    qOptions[0]="Calcium"; 
					qOptions[1]="Chlorine"; 
					qOptions[2]="Carbon"; 
					qOptions[3]="Copper";
                    qAnswer ="3"; 
					break;
            }
        }
        else
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="What does atomic number represent?"; 
				    qAnswer ="protons"; 
				    break;
				
                case 1: 
				    qQuestion ="How does an acid taste? (sour/sweet/bitter/salty)"; 
				    qAnswer ="sour"; 
				    break;
				
                case 2: 
				    qQuestion ="Is base pH greater or less than 7?"; 
					qAnswer ="greater"; 
					break;
				
                case 3: 
				    qQuestion ="What is the symbol for Sodium?"; 
					qAnswer ="na"; 
					break;
				
                case 4: 
				    qQuestion ="What state is ice? (solid/liquid/gas)"; 
					qAnswer ="solid"; 
					break;
				
                case 5: 
				    qQuestion ="What is the symbol for Potassium?"; 
					qAnswer ="k"; 
					break;
				
                case 6: 
				    qQuestion ="What is the symbol for Iron?"; 
					qAnswer ="fe"; 
					break;
				
                case 7: 
				    qQuestion ="How many elements in H2O?"; 
					qAnswer ="2"; 
					break;
				
                case 8: 
				    qQuestion ="What state is steam? (solid/liquid/gas)"; 
				    qAnswer ="gas"; 
				    break;
				
                case 9:
				    qQuestion ="Symbol for Nitrogen?"; 
				    qAnswer ="n"; 
				    break;
				
            }
        }
    }
    else if(courseName == "ComputerScience")
    {
        if(qIsMCQ)
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="CPU stands for?";
                    qOptions[0]="Central Processing Unit"; 
				    qOptions[1]="Central Print Unit";
                    qOptions[2]="Computer Process Unit"; 
				    qOptions[3]="Central Program Unit";
                    qAnswer ="1"; 
				    break;
                    
                case 1: 
				    qQuestion ="C++ file extension?";
                    qOptions[0]=".cpp"; 
				    qOptions[1]=".txt"; 
				    qOptions[2]=".doc"; 
				    qOptions[3]=".exe";
                    qAnswer ="1"; 
				    break;
                    
                case 2: 
				    qQuestion ="Not a loop?";
                    qOptions[0]="for"; 
				    qOptions[1]="while"; 
				    qOptions[2]="if"; 
				    qOptions[3]="do-while";
                    qAnswer ="3"; 
				    break;
                    
                case 3: 
				    qQuestion ="RAM is?";
                    qOptions[0]="Memory"; 
				    qOptions[1]="CPU"; 
				    qOptions[2]="Storage"; 
				    qOptions[3]="Software";
                    qAnswer ="1"; 
				    break;
                    
                case 4: 
				    qQuestion ="HTML is for?";
                    qOptions[0]="Web pages"; 
				    qOptions[1]="Databases"; 
				    qOptions[2]="OS"; 
				    qOptions[3]="Hardware";
                    qAnswer ="1"; 
				    break;
                    
                case 5: 
				    qQuestion ="What does OS stand for?";
                    qOptions[0]="Operating System"; 
				    qOptions[1]="Open Source"; 
				    qOptions[2]="Online Service"; 
				    qOptions[3]="Output System";
                    qAnswer ="1"; 
				    break;
                    
                case 6: 
				    qQuestion ="Python file extension?";
                    qOptions[0]=".py"; 
				    qOptions[1]=".pyt"; 
				    qOptions[2]=".pt"; 
				    qOptions[3]=".python";
                    qAnswer ="1"; 
				    break;
                    
                case 7: 
				    qQuestion ="What is a bug?";
                    qOptions[0]="Feature"; 
				    qOptions[1]="Error"; 
				    qOptions[2]="Update"; 
				    qOptions[3]="Version";
                    qAnswer ="2"; 
				    break;
                    
                case 8: 
				    qQuestion ="What does GUI stand for?";
                    qOptions[0]="Graphical User Interface"; 
				    qOptions[1]="General User Input";
                    qOptions[2]="Global User Interface"; 
				    qOptions[3]="Graphics Utility Interface";
                    qAnswer ="1"; 
				    break;
                    
                case 9: 
				    qQuestion ="What is SQL used for?";
                    qOptions[0]="Web design"; 
				    qOptions[1]="Databases"; 
				    qOptions[2]="Graphics"; 
				    qOptions[3]="Gaming";
                    qAnswer ="2"; 
				    break;
            }
        }
        
        else
        {
            int qNum = rand() % 10;
            switch(qNum)
            {
                case 0: 
				    qQuestion ="How many digits does binary use?";
				    qAnswer ="2";
				    break;
				
                case 1:
				    qQuestion ="What symbol starts a comment in C++? (//)";
				    qAnswer ="//"; 
				    break;
				
                case 2: 
				    qQuestion ="What type of operator is '+'?"; 
				    qAnswer ="arithmetic"; 
				    break;
				
                case 3: 
				    qQuestion ="Which is NOT a data type: int, float, char, loop?"; 
				    qAnswer ="loop"; 
				    break;
				
                case 4: 
				    qQuestion ="Is 'cin' for input or output?"; 
				    qAnswer ="input"; 
				    break;
				
                case 5: 
				    qQuestion ="Is 'cout' for input or output?"; 
				    qAnswer ="output"; 
				    break;
				
                case 6: 
				    qQuestion ="What does IDE stand for? (3 words)"; 
				    qAnswer ="integrated development environment"; 
				    break;
				
                case 7: 
				    qQuestion ="How many bits in a byte?"; 
				    qAnswer ="8"; 
				    break;
				
                case 8: 
			    	qQuestion ="What does API stand for? (3 words)"; 
			    	qAnswer ="application programming interface"; 
			    	break;
				
                case 9: 
			    	qQuestion ="Symbol for AND operator in C++?"; 
			    	qAnswer ="&&"; 
			    	break;
            }
        }
    }

    // (no return value - results set via reference parameters)
}

void practiceQuiz(const string &user, const string &courseName)
{
    int scoreCorrect = 0, scoreWrong = 0;

    // Load existing progress
    string filename = "progress_" + user + "_" + courseName + ".txt";
    ifstream loadProgress(filename.c_str());
    
    if(loadProgress.is_open())
    {
        loadProgress >> scoreCorrect >> scoreWrong;
        loadProgress.close();
    }

    // Generate 10 random questions for this session
    // Parallel arrays replace struct Question
    const int MAX_Q = 10;
    string qQuestions[MAX_Q];
    string qAnswers[MAX_Q];
    bool qIsMCQ[MAX_Q];
    string qOptions[MAX_Q][4];

    for(int i = 0; i < MAX_Q; i++)
    {
        generateRandomQuestion(courseName, qQuestions[i], qAnswers[i], qIsMCQ[i], qOptions[i]);
    }

    int sessionCorrect = 0, sessionWrong = 0;

    for(int i = 0; i < MAX_Q; i++)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\tQuestion " << (i+1) << " of " << MAX_Q << endl;
        cout << "\tSession Score: " << sessionCorrect << " correct, " << sessionWrong << " wrong" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << "\n\t" << qQuestions[i] << "\n\n";

        if(qIsMCQ[i])
        {
            for(int j = 0; j < 4; j++)
            {
                cout << "\t[" << (j+1) << "] " << qOptions[i][j] << "\n";
            }

            string ans;
            cout << "\n\tYour answer (type number or 'quit'): ";
            cin >> ans;

            if(toLower(ans) == "quit")
            {
                cout << "\n\tAre you sure you want to quit?\n";
                cout << "\t[1] Yes, quit without saving\n\t[2] Continue quiz\n\tChoice: ";
                int ch;
                cin >> ch;
                
                if(ch == 1)
                {
                    return;
                }
                
                else
                {
                    i--;
                    continue;
                }
            }

            string userAns = ans;
            int idx = atoi(ans.c_str()) - 1;
            
            if(idx >= 0 && idx < 4)
            {
                userAns = qOptions[i][idx];
            }

            if(checkAnswer(userAns, qOptions[i][atoi(qAnswers[i].c_str())-1], courseName))
            {
                cout << "\n\t? Correct!\n";
                sessionCorrect++;
            }
            
            else
            {
                cout << "\n\t? Wrong! Correct answer: "
                     << qOptions[i][atoi(qAnswers[i].c_str())-1] << "\n";
                sessionWrong++;
            }
        }
        
        else
        {
            // Fill in the blank question
            string ans;
            cout << "\n\tYour answer (or 'quit'): ";
            cin.ignore();
            getline(cin, ans);

            if(toLower(ans) == "quit")
            {
                cout << "\n\tAre you sure you want to quit?\n";
                cout << "\t[1] Yes, quit without saving\n\t[2] Continue quiz\n\tChoice: ";
                int ch;
                cin >> ch;
                
                if(ch == 1)
                {
                    return;
                }
                else
                {
                    i--;
                    continue;
                }
            }

            if(checkAnswer(ans, qAnswers[i], courseName))
            {
                cout << "\n\t? Correct!\n";
                sessionCorrect++;
            }
            
            else
            {
                cout << "\n\t? Wrong! Correct answer: " << qAnswers[i] << "\n";
                sessionWrong++;
            }
        }

        cout << "\n\tPress any key to continue...";
        _getch();
    }

    // Quiz complete - update total progress
    scoreCorrect += sessionCorrect;
    scoreWrong += sessionWrong;

    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tQuiz Complete!" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << "\n\tSession Score: " << sessionCorrect << "/" << MAX_Q << "\n";

    double sessionPercentage = (sessionCorrect * 100.0) / MAX_Q;
    cout << "\tSession Accuracy: " << fixed << setprecision(1) << sessionPercentage << "%\n";

    cout << "\n\t--- Overall Progress ---\n";
    cout << "\tTotal Correct: " << scoreCorrect << "\n";
    cout << "\tTotal Wrong: " << scoreWrong << "\n";
    int total = scoreCorrect + scoreWrong;
    
    if(total > 0)
    {
        double totalPercentage = (scoreCorrect * 100.0) / total;
        cout << "\tOverall Accuracy: " << fixed << setprecision(1) << totalPercentage << "%\n";
    }

    // Save progress
    ofstream prog(filename.c_str());
    prog << scoreCorrect << " " << scoreWrong;
    prog.close();

    cout << "\n\tWould you like to practice again?\n";
    cout << "\t[1] Yes, retake quiz\n";
    cout << "\t[2] No, return to menu\n";
    cout << "\tChoice: ";
    int choice;
    cin >> choice;

    if(choice == 1)
    {
        practiceQuiz(user, courseName); // Recursive call for another round
    }
}



// -------------------------------------------------------------------------------
//  HELPER UTILITIES
// -------------------------------------------------------------------------------

string trim(const string &s)
{
    int start = 0, end = (int)s.size() - 1;
    
    while(start <= end && (s[start]==' '||s[start]=='\t'))
    {
        start++;
    }
    
    while(end >= start && (s[end]==' '||s[end]=='\t'))
    {
        end--;
    }
    
    if(start > end)
    {
        return "";
    }
    return s.substr(start, end - start + 1);
}

bool isStem(const string &course)
{
    return course=="Mathematics"||course=="Physics"||course=="Chemistry"||course=="ComputerScience";
}

bool isInstructor(const string &user)
{
    string u, p, role;
    ifstream f("database.txt");
    while(f >> u >> p >> role)
    {
        if(u == user && role == "instructor") 
		{ 
		    f.close();
        } 
	    return true; 
	}
    f.close();
    return false;
}

// -------------------------------------------------------------------------------
//  DATE COMPARISON  (-1=past, 0=today, 1=future)
// -------------------------------------------------------------------------------

int compareClassDate(const string &classDate)
{
    if((int)classDate.size() < 10)
    {
        return 1;
    }
    time_t now = time(0);
    tm *lt = localtime(&now);
    int todayD = lt->tm_mday, todayM = lt->tm_mon+1, todayY = lt->tm_year+1900;
    int cd = atoi(classDate.substr(0,2).c_str());
    int cm = atoi(classDate.substr(3,2).c_str());
    int cy = atoi(classDate.substr(6,4).c_str());
    
    if(cy != todayY)
    {
        return (cy < todayY) ? -1 : 1;
    }
    
    if(cm != todayM)
    {
        return (cm < todayM) ? -1 : 1;
    }
    
    if(cd != todayD)
    {
        return (cd < todayD) ? -1 : 1;
    }
    return 0;
}

// -------------------------------------------------------------------------------
//  INSTRUCTOR-MANAGED ONLINE CLASSES
//  File: classes_<course>.txt
//  Each line: <owner> <date DD/MM/YYYY> <startTime> <endTime> <link> <openFlag N|O>
// -------------------------------------------------------------------------------

int loadClasses(const string &courseName,
                string owners[], string dates[], string starts[],
                string ends[], string links[], char opens[], int maxCnt)
{
    int cnt = 0;
    string fn = "classes_" + courseName + ".txt";
    ifstream f(fn.c_str());
    string owner, date, startT, endT, link, openFlag;
    
    while(cnt < maxCnt && f >> owner >> date >> startT >> endT >> link >> openFlag)
    {
        owners[cnt]=owner; 
		dates[cnt]=date; 
		starts[cnt]=startT;
        ends[cnt]=endT;    
		links[cnt]=link; 
		opens[cnt]=openFlag[0];
        cnt++;
    }
    f.close();
    return cnt;
}

void saveClasses(const string &courseName,const string owners[], const string dates[], const string starts[], const string ends[], const string links[], const char opens[], int cnt)
{
    string fn = "classes_" + courseName + ".txt";
    ofstream f(fn.c_str());
    
    for(int i=0;i<cnt;i++)
    {
        f << owners[i] << " " << dates[i] << " " << starts[i] << " " << ends[i]   << " " << links[i] << " " << opens[i]  << "\n";
    }
    f.close();
}

// -------------------------------------------------------------------------------
//  ATTENDANCE
//  File: attendance_<student>_<course>.txt  -- lines: <classIndex> <P|A>
// -------------------------------------------------------------------------------

void loadAttendance(const string &user, const string &courseName,
                    char att[], int &cnt)
{
    cnt = 0;
    
    for(int i=0;i<50;i++)
    {
        att[i]='N';
    }
    
    string fn = "attendance_" + user + "_" + courseName + ".txt";
    ifstream f(fn.c_str());
    int idx; char status;
    
    while(f >> idx >> status)
    {
        if(idx >= 0 && idx < 50) 
		{ 
		    att[idx]=status;
        }
        
	    cnt++; 
	 }
	 
    f.close();
}

void saveAttendance(const string &user, const string &courseName, const char att[], int totalClasses)
{
    string fn = "attendance_" + user + "_" + courseName + ".txt";
    ofstream f(fn.c_str());
    
    for(int i=0;i<totalClasses;i++)
    {
        if(att[i]=='P'||att[i]=='A') 
		f << i << " " << att[i] << "\n";
    }
    f.close();
}

// -------------------------------------------------------------------------------
//  STUDENT ONLINE CLASSES
// -------------------------------------------------------------------------------

void studentOnlineClasses(const string &user, const string &courseName)
{
    const int MAXC = 50;
    string owners[MAXC], dates[MAXC], starts[MAXC], ends[MAXC], links[MAXC];
    char opens[MAXC];

    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\tOnline Classes (" << courseName << ")" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << "\t[1] View Classes\n";
        cout << "\t[2] View Attendance\n";
        cout << "\t[3] Return\n";
        cout << "\tEnter your choice: ";
        int ch; 
		cin >> ch;
		
        if(ch == 3)
        {
            return;
        }

        if(ch == 1)
        {
            while(true)
            {
                int cnt = loadClasses(courseName,owners,dates,starts,ends,links,opens,MAXC);
                system("cls");
                cout << "\t" << setfill('*') << setw(50) << " " << endl;
                cout << setfill(' ') << "\t\tView Classes (" << courseName << ")" << endl;
                cout << "\t" << setfill('*') << setw(50) << " " << endl;

                if(cnt == 0)
                {
                    cout << "\n\tNo classes have been added yet.\n";
                    cout << "\tPress any key to return..."; 
					_getch(); 
					break;
                }
                
                for(int i=0;i<cnt;i++)
                {
                    cout << "\t[" << (i+1) << "] " << dates[i] << "  "
                         << starts[i] << " - " << ends[i] << "\n";
                }
                cout << "\t[" << (cnt+1) << "] Return\n";
                cout << "\tEnter your choice: ";
                int sel; 
				cin >> sel;
				
                if(sel == cnt+1)
                {
                    break;
                }
                
                if(sel < 1 || sel > cnt) 
				{ 
				    cout << "\tInvalid! Press any key..."; 
					_getch(); 
				    continue; 
				}

                int idx = sel - 1;
                int rel = compareClassDate(dates[idx]);
                bool isOpen = (opens[idx] == 'O');

                while(true)
                {
                    system("cls");
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    cout << setfill(' ') << "\t\t\tJoin Class" << endl;
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    cout << "\n\t" << links[idx] << "\n\n";
                    cout << "\t[1] Fill Attendance\n";
                    cout << "\t[2] Return to View Classes\n";
                    cout << "\tEnter your choice: ";
                    int jc; 
					cin >> jc;
                    
                    if(jc == 2)
                    {
                        break;
                    }

                    if(jc == 1)
                    {
                        system("cls");
                        cout << "\t" << setfill('*') << setw(50) << " " << endl;
                        cout << setfill(' ') << "\t\t\tAttendance" << endl;
                        cout << "\t" << setfill('*') << setw(50) << " " << endl;

                        if(rel > 0 && !isOpen)
                        {
                            cout << "\n\t\tComing soon!\n";
                            cout << "\n\tPress any key to return..."; 
							_getch();
                        }
                        
                        else
                        {
                            cout << "\t[1] Present\n\t[2] Absent\n";
                            cout << "\tEnter your choice: ";
                            int ac; 
							cin >> ac;
                            char att[50]; 
							int attCnt;
                            loadAttendance(user, courseName, att, attCnt);
                            
                            if(ac==1)
                            {
                                att[idx]='P';
                            }
                            
                            else if(ac==2)
                            {
                                att[idx]='A';
                            }
                            
                            else 
							{ 
							    cout << "\tInvalid!\n";
							    _getch(); continue; 
							}
							
                            saveAttendance(user, courseName, att, cnt);
                            system("cls");
                            cout << "\n\t" << (ac==1 ? "Attendance marked as Present!" : "Attendance marked as Absent.") << "\n";
                            cout << "\tPress any key to continue..."; 
							_getch();
                        }
                    }
                    
                    else 
					{ 
					    cout << "\tInvalid! Press any key..."; 
					    _getch(); 
					}
                }
            }
        }
        else if(ch == 2)
        {
            int cnt = loadClasses(courseName,owners,dates,starts,ends,links,opens,MAXC);
            char att[50]; 
			int attCnt;
            loadAttendance(user, courseName, att, attCnt);

            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tView Attendance (" << courseName << ")" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            if(cnt == 0) 
			{ 
			    cout << "\n\tNo classes yet.\n"; 
			}
            
            else
            {
                for(int i=0;i<cnt;i++)
                {
                    int rel = compareClassDate(dates[i]);
                    bool isOpen = (opens[i] == 'O');
                    string status;
                    
					if(rel > 0 && !isOpen)
                    {
                        status = "[Coming Soon!]";
                    }
                    else if(att[i] == 'P')
                    {
                        status = "[O]";
                    }
                    
                    else
                    {
                        status = "[X]";
                    }
                    cout << "\t" << (i+1) << ". (" << dates[i] << ", " << starts[i] << " - " << ends[i] << ")\t" << status << "\n";
                }
            }
            cout << "\n\tPress any key to return..."; 
			_getch();
        }
        
        else 
		{ 
		    cout << "\tInvalid! Press any key..."; 
			_getch(); 
		}
    }
}

// -------------------------------------------------------------------------------
//  INSTRUCTOR ONLINE CLASSES
// -------------------------------------------------------------------------------

void instrOnlineClasses(const string &user, const string &courseName)
{
    const int MAXC = 50;
    string owners[MAXC], dates[MAXC], starts[MAXC], ends[MAXC], links[MAXC];
    char opens[MAXC];

    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\tOnline Class (" << courseName << ")" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << "\t[1] Add\n\t[2] Remove\n\t[3] Attendance\n\t[4] Return\n";
        cout << "\tEnter your choice: ";
        int ch; 
		cin >> ch;
        
        if(ch == 4)
        {
            return;
        }

        int cnt = loadClasses(courseName,owners,dates,starts,ends,links,opens,MAXC);

        if(ch == 1)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAdd Online Class" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            string link, date, startT, endT;
            cin.ignore();
            cout << "\tEnter link (e.g. meet.google.com/xxx-xxx-xxx): "; 
			getline(cin,link);
			link=trim(link);
            cout << "\tEnter date (DD/MM/YYYY): ";                        
			getline(cin,date); 
			date=trim(date);
            cout << "\tEnter start time (e.g. 10.00AM): ";                
			getline(cin,startT); 
			startT=trim(startT);
            cout << "\tEnter end time (e.g. 12.00PM): ";                  
			getline(cin,endT);   
			endT=trim(endT);

            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tConfirm Class" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << "\tLink : " << link  << "\n";
            cout << "\tDate : " << date  << "\n";
            cout << "\tTime : " << startT << " - " << endT << "\n\n";
            cout << "\t[1] Confirm\n\t[2] Cancel\n\tEnter your choice: ";
            int conf; 
			cin >> conf;
            
            if(conf == 1 && cnt < MAXC)
            {
                owners[cnt]=user; 
				dates[cnt]=date; 
				starts[cnt]=startT;
                ends[cnt]=endT;
				links[cnt]=link;  
				opens[cnt]='N';
                cnt++;
                saveClasses(courseName,owners,dates,starts,ends,links,opens,cnt);
                cout << "\n\tClass added successfully!\n";
            }
            cout << "\tPress any key to continue..."; 
			_getch();
        }
        
        else if(ch == 2)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tRemove Online Class" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            int myIdxs[MAXC], myCnt=0;
            for(int i=0;i<cnt;i++)
            {
                if(owners[i]==user)
                {
                    cout << "\t[" << (myCnt+1) << "] " << dates[i] << "  " << starts[i] << " - " << ends[i] << "\n";
                }
                myIdxs[myCnt++]=i;
            }
            
            if(myCnt==0)
			{ 
			    cout<<"\n\tYou have no classes to remove.\n"; 
			    cout<<"\tPress any key...";
			    _getch(); 
			    continue; 
			}
			
            cout << "\tEnter class number to remove (0 to cancel): ";
            int sel; 
			cin>>sel;
			
            if(sel<1||sel>myCnt)
            {
                continue;
            }
            cout << "\tAre you sure? [1] Yes  [2] No: ";
            int conf; 
			cin>>conf;
			
            if(conf!=1)
            {
                continue;
            }

            int removeIdx = myIdxs[sel-1];
            string no[MAXC],nd[MAXC],ns[MAXC],ne[MAXC],nl[MAXC]; 
			char no2[MAXC]; 
			int nc=0;
			
            for(int i=0;i<cnt;i++)
            {
                if(i!=removeIdx)
				{ 
				    no[nc]=owners[i];
                }
				nd[nc]=dates[i];ns[nc]=starts[i];ne[nc]=ends[i];nl[nc]=links[i];no2[nc]=opens[i];nc++; 
			}
            saveClasses(courseName,no,nd,ns,ne,nl,no2,nc);
            cout<<"\n\tClass removed successfully.\n"; 
			cout<<"\tPress any key...";
			_getch();
        }
        
        else if(ch == 3)
        {
            if(cnt==0)
			{ 
			    cout<<"\n\tNo classes yet.\n"; cout<<"\tPress any key...";
			    _getch(); 
			    continue; 
			}
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAttendance - Select Class" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            
            for(int i=0;i<cnt;i++)
            {
                cout<<"\t["<<(i+1)<<"] "<<dates[i]<<"  "<<starts[i]<<" - "<<ends[i]<<"\n";
            }
            
            cout<<"\t["<<(cnt+1)<<"] Return\n\tEnter your choice: ";
            int sel; 
			cin>>sel;
			
            if(sel==cnt+1||sel<1||sel>cnt)
            {
                continue;
            }
            
            int classIdx=sel-1;

            while(true)
            {
                system("cls");
                cout << "\t" << setfill('*') << setw(50) << " " << endl;
                cout << setfill(' ') << "\t\tAttendance for " << dates[classIdx] << ", " << starts[classIdx] << endl;
                cout << "\t" << setfill('*') << setw(50) << " " << endl;
                cout << "\t[1] View Attendance\n\t[2] Open Attendance\n\t[3] Change Attendance\n\t[4] Return\n";
                cout << "\tEnter your choice: ";
                int ac; 
				cin>>ac;
                
                if(ac==4)
                {
                    break;
                }

                if(ac==1)
                {
                    system("cls");
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    cout << setfill(' ') << "\t\tAttendance List" << endl;
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    string su,sp,sr; 
					bool any=false;
                    ifstream db("database.txt");
                    
                    while(db>>su>>sp>>sr)
                    {
                        if(sr!="student")
                        {
                            continue;
                        }
                        
                        string fu,fc; 
						bool enrolled=false;
                        ifstream cd("coursesdatabase.txt");
                        
                        while(cd>>fu>>fc)
                        {
                            if(fu==su&&fc==courseName)
							{
							    enrolled=true;
                            }
						break;
						
						}
                        cd.close();
                        
                        if(!enrolled)
                        {
                            continue;
                        }
                        
                        char att[50]; 
						int attCnt;
                        loadAttendance(su,courseName,att,attCnt);
                        cout<<"\t"<<su<<"\t\t"<<(att[classIdx]=='P'?"[O]":"[X]")<<"\n";
                        any=true;
                    }
                    db.close();
                    
                    if(!any)
                    {
                        cout<<"\n\tNo enrolled students found.\n";
                    }
                    
                    cout<<"\n\tPress any key to return..."; 
					_getch();
                }
                
                else if(ac==2)
                {
                    cnt = loadClasses(courseName,owners,dates,starts,ends,links,opens,MAXC);
                    opens[classIdx]='O';
                    saveClasses(courseName,owners,dates,starts,ends,links,opens,cnt);
                    cout<<"\n\tAttendance is now open for this class!\n";
                    cout<<"\tPress any key...";
					_getch();
                }
                
                else if(ac==3)
                {
                    system("cls");
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    cout << setfill(' ') << "\t\tChange Attendance" << endl;
                    cout << "\t" << setfill('*') << setw(50) << " " << endl;
                    string stuList[100]; 
					int stuCnt=0;
                    string su,sp,sr;
                    ifstream db("database.txt");
                    
                    while(db>>su>>sp>>sr)
                    {
                        if(sr!="student")
                        {
                            continue;
                        }
                        
                        string fu,fc; 
						bool enrolled=false;
                        ifstream cd("coursesdatabase.txt");
                        
                        while(cd>>fu>>fc)
                        {
                            if(fu==su&&fc==courseName)
							{
							    enrolled=true;
                            }
						break;
						}
                        cd.close();
                        
                        if(!enrolled)
                        {
                            continue;
                        }
                        cout<<"\t["<<(stuCnt+1)<<"] "<<su<<"\n";
                        stuList[stuCnt++]=su;
                    }
                    db.close();
                    
                    if(stuCnt==0)
					{
					    cout<<"\n\tNo enrolled students.\n";
					    cout<<"\tPress any key...";
					    _getch();
					    continue;
					}
					
                    cout<<"\tSelect student (0 to cancel): ";
                    int stu; 
					cin>>stu;
					
                    if(stu<1||stu>stuCnt)
                    {
                        continue;
                    }
                    
                    string targetStu=stuList[stu-1];
                    char att[50];
					int attCnt;
                    loadAttendance(targetStu,courseName,att,attCnt);
                    cout<<"\tSet attendance for "<<targetStu<<":\n\t[1] Present  [2] Absent\n\tEnter choice: ";
                    int na; 
					cin>>na;
                    
                    if(na==1)
                    {
                        att[classIdx]='P';
                    }
                    
                    else if(na==2)
                    {
                        att[classIdx]='A';
                    }
                    
                    else 
					{
					    cout<<"\tInvalid!\n";
						_getch();
						continue;
					}
					
                    saveAttendance(targetStu,courseName,att,cnt);
                    cout<<"\n\tAttendance updated!\n";
					 cout<<"\tPress any key...";
					 _getch();
                }
                
                else 
				{
				    cout<<"\tInvalid! Press any key..."
					;_getch();
				}
            }
        }
        
        else 
		{
		    cout<<"\tInvalid! Press any key...";
		    _getch();
		}
    }
}

// -------------------------------------------------------------------------------
//  ASSIGNMENTS
//  File: assignments_<course>.txt  -- each line: <owner> <title> <due> <desc~spaced>
// -------------------------------------------------------------------------------

void instrAssignments(const string &user, const string &courseName)
{
    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\tAssignments (" << courseName << ")" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << "\t[1] Add Assignment\n\t[2] Remove Assignment\n\t[3] Return\n";
        cout << "\tEnter your choice: ";
        int ch; 
		cin>>ch;
        if(ch==3)
        {
            return;
        }

        if(ch==1)
        {
            string title,due,desc;
            cin.ignore();
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAdd Assignment" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout<<"\tTitle (no spaces): "; 
			getline(cin,title); 
			title=trim(title);
            
            for(int i=0;i<(int)title.size();i++)
            {
                if(title[i]==' ') 
				title[i]='_';
            }
            cout<<"\tDue date (DD/MM/YYYY): ";
			getline(cin,due); 
			due=trim(due);
            cout<<"\tDescription: ";
			getline(cin,desc);
			desc=trim(desc);

            cout<<"\n\tTitle: "<<title<<"\n\tDue: "<<due<<"\n\tDesc: "<<desc<<"\n";
            cout<<"\t[1] Confirm  [2] Cancel\n\tEnter choice: ";
            int conf; 
			cin>>conf;
            
            if(conf==1)
            {
                for(int i=0;i<(int)desc.size();i++)
                {
                    if(desc[i]==' ') 
					desc[i]='~';
                }
                ofstream f(("assignments_"+courseName+".txt").c_str(),ios::app);
                f<<user<<" "<<title<<" "<<due<<" "<<desc<<"\n";
                f.close();
                cout<<"\n\tAssignment added!\n";
            }
            
            cout<<"\tPress any key...";
			_getch();
        }
        
        else if(ch==2)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tRemove Assignment" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            string aUser[100],aTitle[100],aDue[100],aDesc[100]; 
			int cnt=0;
            ifstream f(("assignments_"+courseName+".txt").c_str());
            string u2,t,d,desc;
            int myCnt=0;
            
            while(cnt<100&&f>>u2>>t>>d>>desc)
            { 
			    aUser[cnt]=u2;
			    aTitle[cnt]=t;
			    aDue[cnt]=d;
			    aDesc[cnt]=desc;
			    cnt++; 
			}
			
            f.close();
            
            for(int i=0;i<cnt;i++)
            {
                if(aUser[i]==user)
				{
					myCnt++;
				}
				
			cout<<"\t["<<myCnt<<"] "<<aTitle[i]<<" (due "<<aDue[i]<<")\n";
			}
			
            if(myCnt==0)
			{
			    cout<<"\n\tNo assignments to remove.\n";cout<<"\tPress any key...";
			    _getch();
			    continue;
			}
			
            cout<<"\tEnter number to remove (0 to cancel): ";
            int sel; 
			cin>>sel; 
            
			if(sel<1||sel>myCnt)
            {
                continue;
            }
            
            int found=0,removeIdx=-1;
            
            for(int i=0;i<cnt;i++)
            {
                if(aUser[i]==user)
				{
					found++;
				}
				
				if(found==sel)
			    {
				    removeIdx=i;
					break;
				}
			}
			
            if(removeIdx==-1)
            {
                continue;
            }
            
            cout<<"\tRemove \""<<aTitle[removeIdx]<<"\"? [1] Yes  [2] No: ";
            int conf; 
			cin>>conf;
            
			if(conf!=1)
            {
                continue;
            }
            ofstream tf(("assignments_"+courseName+"_tmp.txt").c_str());
            
            for(int i=0;i<cnt;i++)
            {
                if(i!=removeIdx) 
				tf<<aUser[i]<<" "<<aTitle[i]<<" "<<aDue[i]<<" "<<aDesc[i]<<"\n";
            }
            
            tf.close();
            remove(("assignments_"+courseName+".txt").c_str());
            rename(("assignments_"+courseName+"_tmp.txt").c_str(),("assignments_"+courseName+".txt").c_str());
            cout<<"\n\tAssignment removed!\n"; 
			cout<<"\tPress any key...";
			_getch();
        }
        
        else 
		{
		    cout<<"\tInvalid! Press any key...";
			_getch();
		}
    }
}

void studentAssignments(const string &courseName)
{
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tAssignments (" << courseName << ")" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    ifstream f(("assignments_"+courseName+".txt").c_str());
    string u,t,d,desc; 
	int cnt=0;
	
    while(f>>u>>t>>d>>desc)
    {
        cnt++;
        
        for(int i=0;i<(int)desc.size();i++)
        {
            if(desc[i]=='~') 
			desc[i]=' ';
        }
        
        for(int i=0;i<(int)t.size();i++)
        {
            if(t[i]=='_')    
			t[i]=' ';
        }
        cout<<"\t"<<cnt<<". ["<<t<<"]  Due: "<<d<<"\n\t   "<<desc<<"\n\n";
    }
    f.close();
    
    if(cnt==0)
    {
        cout<<"\n\tNo assignments posted yet.\n";
    }
    cout<<"\n\tPress any key to return..."; 
	_getch();
}

// -------------------------------------------------------------------------------
//  LEARNING MATERIALS
//  File: materials_<course>.txt  -- each line: <owner> <title_underscored> <content_tilded>
// -------------------------------------------------------------------------------

void instrMaterials(const string &user, const string &courseName)
{
    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\tLearning Materials (" << courseName << ")" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout<<"\t[1] Add Material\n\t[2] Remove Material\n\t[3] Return\n";
        cout<<"\tEnter your choice: ";
        int ch; 
		cin>>ch;
		
        if(ch==3)
        {
            return;
        }

        if(ch==1)
        {
            string title,content;
            cin.ignore();
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAdd Material" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout<<"\tTitle: "; 
			getline(cin,title); 
			title=trim(title);
			
            for(int i=0;i<(int)title.size();i++)
            {
                if(title[i]==' ') 
				title[i]='_';
            }
            
            cout<<"\tContent: "; 
			getline(cin,content); content=trim(content);
            
            for(int i=0;i<(int)content.size();i++)
            {
                if(content[i]==' ') 
				content[i]='~';
            }
            
            cout<<"\n\t[1] Confirm  [2] Cancel\n\tEnter choice: ";
            int conf; 
			cin>>conf;
            if(conf==1)
            {
                ofstream f(("materials_"+courseName+".txt").c_str(),ios::app);
                f<<user<<" "<<title<<" "<<content<<"\n"; f.close();
                cout<<"\n\tMaterial added!\n";
            }
            
            cout<<"\tPress any key...";
			_getch();
        }
        
        else if(ch==2)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tRemove Material" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            string mUser[100],mTitle[100],mContent[100];
			int cnt=0;
            ifstream f(("materials_"+courseName+".txt").c_str());
            string u2,t,c;
            
            while(cnt<100&&f>>u2>>t>>c)
			{
				mUser[cnt]=u2;
				mTitle[cnt]=t;
				mContent[cnt]=c;
				cnt++;
			}
            f.close();
            int myCnt=0;
            
            for(int i=0;i<cnt;i++)
            {
                if(mUser[i]==user)
				{
					myCnt++;
				}
				
				cout<<"\t["<<myCnt<<"] "<<mTitle[i]<<"\n";
			}
			
            if(myCnt==0)
			{
            	cout<<"\n\tNo materials to remove.\n";
				cout<<"\tPress any key...";
				_getch();
				continue;
			}
			
            cout<<"\tEnter number to remove (0 to cancel): ";
            int sel; 
			cin>>sel;
			 
			if(sel<1||sel>myCnt)
            {
                continue;
            }
            
            int found=0,removeIdx=-1;
            
            for(int i=0;i<cnt;i++)
            {
                if(mUser[i]==user)
				{
					found++;
				}
				
			    if(found==sel)
			    {
				    removeIdx=i;
				    break;
			    }
			}
            if(removeIdx==-1)
            {
                continue;
            }
            
            cout<<"\tRemove \""<<mTitle[removeIdx]<<"\"? [1] Yes  [2] No: ";
            int conf; 
			cin>>conf; 
			
			if(conf!=1)
            {
                continue;
            }
            
            ofstream tf(("materials_"+courseName+"_tmp.txt").c_str());
            
            for(int i=0;i<cnt;i++)
            {
                if(i!=removeIdx) 
				tf<<mUser[i]<<" "<<mTitle[i]<<" "<<mContent[i]<<"\n";
            }
            
            tf.close();
            remove(("materials_"+courseName+".txt").c_str());
            rename(("materials_"+courseName+"_tmp.txt").c_str(),("materials_"+courseName+".txt").c_str());
            cout<<"\n\tMaterial removed!\n"; 
			cout<<"\tPress any key...";
			_getch();
        }
        
        else 
		{
		    cout<<"\tInvalid! Press any key...";
		    _getch();
		}
    }
}

void studentMaterials(const string &courseName)
{
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tLearning Materials (" << courseName << ")" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    ifstream f(("materials_"+courseName+".txt").c_str());
    string u,t,c; 
	int cnt=0;
    
    while(f>>u>>t>>c)
    {
        cnt++;
        for(int i=0;i<(int)t.size();i++)
        {
            if(t[i]=='_') 
			t[i]=' ';
        }
        
        for(int i=0;i<(int)c.size();i++)
        {
            if(c[i]=='~') 
			c[i]=' ';
        }
        cout<<"\t"<<cnt<<". "<<t<<"\n\t   "<<c<<"\n\n";
    }
    f.close();
    
    if(cnt==0)
    {
        cout<<"\n\tNo materials posted yet.\n";
    }
    
	cout<<"\n\tPress any key to return..."; 
	_getch();
}

// -------------------------------------------------------------------------------
//  GRADING
//  File: grades_<student>_<course>.txt  -- line: <asgn> <midterm> <finals>
//  midterm weighted = (mdtm/50)*20   asgn capped at 20   finals = (fnl/100)*60
// -------------------------------------------------------------------------------

void instrGrading(const string &user, const string &courseName)
{
    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\tGrading (" << courseName << ")" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout<<"\t[1] Enter/Update Grades\n\t[2] View All Grades\n\t[3] Return\n";
        cout<<"\tEnter your choice: ";
        int ch; 
		cin>>ch;
		
        if(ch==3)
        {
            return;
        }

        // Build enrolled student list
        string stuList[100]; 
		int stuCnt=0;
        string su,sp2,sr;
        ifstream db("database.txt");
        
        while(db>>su>>sp2>>sr)
        {
            if(sr!="student")
            {
                continue;
            }
            string fu,fc; 
			bool enrolled=false;
            ifstream cd("coursesdatabase.txt");
            
            while(cd>>fu>>fc)
            {
                if(fu==su&&fc==courseName)
				{
					enrolled=true;
			    }
                break;
			}
            cd.close();
            
            if(enrolled)
            {
                stuList[stuCnt++]=su;
            }
        }
        db.close();
        
        if(stuCnt==0)
		{
		    cout<<"\n\tNo enrolled students.\n";
			cout<<"\tPress any key...";
			_getch();
			continue;
		}

        if(ch==1)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tSelect Student" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            
            for(int i=0;i<stuCnt;i++)
            {
                cout<<"\t["<<(i+1)<<"] "<<stuList[i]<<"\n";
            }
            cout<<"\tEnter choice (0 to cancel): ";
            int sel; 
			cin>>sel; 
			
			if(sel<1||sel>stuCnt)
            {
                continue;
            }
            
            string ts=stuList[sel-1];
            string gfn="grades_"+ts+"_"+courseName+".txt";
            double a=0,m=0,fn=0;
            ifstream gf(gfn.c_str()); 
			
			if(gf.is_open())
			{
			    gf>>a>>m>>fn;gf.close();
			}
			
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tGrades for " << ts << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout<<"\tCurrent: Assignment="<<a<<"/20  Midterm="<<m<<"/50  Finals="<<fn<<"/100\n\n";
            cout<<"\tAssignment marks (out of 20): "; 
			cin>>a; 
			
			if(a<0)
            {
                a=0;
            }
			
			if(a>20)
            {
                a=20;
            }
            
            cout<<"\tMidterm marks   (out of 50): ";
			cin>>m; 
			
			if(m<0)
            {
                m=0;
            }
			
			if(m>50)
            {
                m=50;
            }
            cout<<"\tFinals marks    (out of 100): "; 
			cin>>fn;
			
			if(fn<0)
            {
                fn=0;
            }
			
			if(fn>100)
            {
                fn=100;
            }
            
            double mw=(m/50.0)*20.0, fw=(fn/100.0)*60.0, tot=a+mw+fw;
            cout<<"\n\tCalculated Total: "<<fixed<<setprecision(1)<<tot<<"/100\n";
            cout<<"\t[1] Save  [2] Cancel\n\tEnter choice: ";
            int conf; cin>>conf;
            if(conf==1)
			{ 
			    ofstream gfOut(gfn.c_str()); 
				gfOut<<a<<" "<<m<<" "<<fn<<"\n"; 
				gfOut.close(); 
				cout<<"\n\tGrades saved!\n"; 
			}
            cout<<"\tPress any key...";
			_getch();
        }
        else if(ch==2)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAll Grades (" << courseName << ")" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout<<setfill(' ')<<setw(16)<<"Student"<<setw(8)<<"Asgn"<<setw(8)<<"Mdtm"<<setw(8)<<"Fnls"<<setw(8)<<"Total"<<setw(6)<<"Grade\n";
            cout<<"\t"<<string(50,'-')<<"\n";
            
            for(int i=0;i<stuCnt;i++)
            {
                double a=0,m=0,fn=0;
                ifstream gf(("grades_"+stuList[i]+"_"+courseName+".txt").c_str());
                
                if(gf.is_open())
				gf>>a>>m>>fn;gf.close();
				
                double mw=(m/50.0)*20.0,fw=(fn/100.0)*60.0,tot=a+mw+fw;
                string grade;
                
                if(tot>=80)
                {
                    grade="A";
                } 
                
				else if(tot>=70)
                {
                    grade="B";
                }
                
                else if(tot>=60)
                {
                    grade="C";
                } 
                
				else if(tot>=50)
                {
                    grade="D";
                }
				
				else
                {
                    grade="F";
                }
                
                cout<<"\t"<<setw(16)<<stuList[i]<<setw(8)<<a<<setw(8)<<m<<setw(8)<<fn<<setw(8)<<fixed<<setprecision(1)<<tot<<setw(6)<<grade<<"\n";
            }
            cout<<"\n\tPress any key to return...";
			_getch();
        }
        else 
		{
		    cout<<"\tInvalid! Press any key...";
		    _getch();
		}
    }
}

void studentGrades(const string &user, const string &courseName)
{
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tGrades/Performance (" << courseName << ")" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    string gfn="grades_"+user+"_"+courseName+".txt";
    double a=0,m=0,fn=0;
    ifstream gf(gfn.c_str());
    
    if(gf.is_open()&&gf>>a>>m>>fn)
    {
        double mw=(m/50.0)*20.0,fw=(fn/100.0)*60.0,tot=a+mw+fw;
        string grade;
        
        if(tot>=80)
        {
            grade="A";
        } 
        
		else if(tot>=70)
        {
            grade="B";
        }
        
        else if(tot>=60)
        {
            grade="C";
        }
		 
		else if(tot>=50)
        {
            grade="D";
        }
		 
		else
        {
            grade="F";
        }
        
        cout<<"\n\tAssignment  : "<<a<<" / 20  (weighted: "<<fixed<<setprecision(1)<<a<<")\n";
        cout<<"\tMidterm     : "<<m<<" / 50  (weighted: "<<mw<<" / 20)\n";
        cout<<"\tFinals      : "<<fn<<" / 100 (weighted: "<<fw<<" / 60)\n";
        cout<<"\t"<<string(40,'-')<<"\n";
        cout<<"\tTotal       : "<<tot<<" / 100\n";
        cout<<"\tGrade       : "<<grade<<"\n";
        gf.close();
    }
    else 
	{ 
	    cout<<"\n\tNo grades recorded yet.\n"; 
	    
	    if(gf.is_open())
        {
            gf.close();
        } 
	}
    cout<<"\n\tPress any key to return..."; 
	_getch();
}

// -------------------------------------------------------------------------------
//  STUDENT VIEW INSTRUCTORS
// -------------------------------------------------------------------------------

void studentViewInstructors(const string &courseName)
{
    string instrNames[50]; 
	int iCnt=0;
    string fu,fc;
    ifstream in("instrcoursesdatabase.txt");
    
    while(in>>fu>>fc)
    {
        if(fc==courseName&&iCnt<50) 
		instrNames[iCnt++]=fu;
    }
    in.close();

    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tInstructors for " << courseName << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;

    if(iCnt==0)
    {
        cout<<"\n\tNo registered instructors for this course yet.\n";
        cout<<"\tPress any key to return..."; 
		_getch(); 
		return;
    }
    
    for(int i=0;i<iCnt;i++)
    {
        string dn="";
        ifstream nf(("instrname_"+instrNames[i]+".txt").c_str());
        
        if(nf.is_open())
		{
		    getline(nf,dn);
		    nf.close();
		}
		
        cout<<"\t["<<(i+1)<<"] "<<(dn.empty()?instrNames[i]:dn)<<"\n";
    }
    cout<<"\n\tType 'return' to quit, or enter a number to view profile: ";
    string inp; 
	cin>>inp;
	
    if(inp=="return")
    {
        return;
    }
    
    int sel=atoi(inp.c_str());
    
    if(sel<1||sel>iCnt)
    {
        return;
    }

    string ti=instrNames[sel-1];
    string dn="",desc="";
    ifstream nf(("instrname_"+ti+".txt").c_str()); 
    
	if(nf.is_open())
	{
		getline(nf,dn);
		nf.close();
	}
	
    ifstream df(("instrdesc_"+ti+".txt").c_str()); 
    
	if(df.is_open())
	{
		getline(df,desc);
		df.close();
	}
	
    string stemC="",langC="";
    ifstream ic("instrcoursesdatabase.txt");
    
    while(ic>>fu>>fc)
    {
        if(fu==ti)
		{
			if(isStem(fc))
			stemC=fc;
        }
        
	    else
        {
            langC=fc;
        }
	}
    ic.close();

    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\t" << (dn.empty()?ti:dn) << "'s Profile" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    
    if(!dn.empty())
    {
        cout<<"\t"<<dn<<"\n";
    }
    
    if(!desc.empty())
    {
        cout<<"\t"<<desc<<"\n";
    }
    
    if(!stemC.empty()||!langC.empty())
    {
        cout<<"\tCurrently Teaching: ";
        
        if(!stemC.empty()&&!langC.empty())
        {
            cout<<stemC<<" and "<<langC;
        }
        
        else
        {
            cout<<(stemC.empty()?langC:stemC);
        }
        cout<<"\n";
    }
    cout<<"\n\tPress any key to return..."; 
	_getch();
}

// -------------------------------------------------------------------------------
//  STUDENT OVERVIEW SUB-MENU
// -------------------------------------------------------------------------------

void studentOverview(const string &user, const string &courseName)
{
    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << setw(20) << "\t" << courseName << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout<<"\t[1] Information\n\t[2] Assignments\n\t[3] View Learning Materials\n";
        cout<<"\t[4] View Instructors\n\t[5] View Grades/Performance\n\t[6] List of Students\n\t[7] Return\n";
        cout<<"\tEnter your choice: ";
        int ch; 
		cin>>ch;
		
        if(ch==7)
        {
            return;
        }
        system("cls");
        
        if(ch==1)
        {
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(20) << "\t" << courseName << " - Information" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            
            if(courseName=="English")
            {
                cout<<"\tLearn English grammar, vocabulary, and communication skills.\n";
            }
            
            else if(courseName=="French")
            {
                cout<<"\tLearn French basics: greetings, vocabulary, and simple phrases.\n";
            }
            
            else if(courseName=="German")
            {
                cout<<"\tLearn German fundamentals: pronunciation, basic words, and grammar.\n";
            }
            
            else if(courseName=="Malay")
            {
                cout<<"\tLearn Malay language: common words, phrases, and grammar.\n";
            }
            
            else if(courseName=="Mathematics")
            {
                cout<<"\tMaster arithmetic, algebra, and problem-solving skills.\n";
            }
            
            else if(courseName=="Physics")
            {
                cout<<"\tUnderstand forces, energy, motion, and fundamental physics laws.\n";
            }
            
            else if(courseName=="Chemistry")
            {
                cout<<"\tExplore elements, compounds, reactions, and chemical properties.\n";
            }
            
            else if(courseName=="ComputerScience")
            {
                cout<<"\tLearn programming concepts, algorithms, and computer fundamentals.\n";
            }
            
            else
            {
                cout<<"\tNo information available.\n";
            }
            
            cout<<"\n\tPress any key to return..."; 
			_getch();
        }
        
        else if(ch==2)
        {
            studentAssignments(courseName);
        }
        
        else if(ch==3)
        {
            studentMaterials(courseName);
        }
        
        else if(ch==4)
        {
            studentViewInstructors(courseName);
        }
        
        else if(ch==5)
        {
            studentGrades(user,courseName);
        }
        
        else if(ch==6)
        {
            viewStudentList(courseName);
        }
        
        else 
		{
		    cout<<"\tInvalid! Press any key...";
			_getch();
		}
    }
}

// -------------------------------------------------------------------------------
//  INSTRUCTOR COURSE MENU
// -------------------------------------------------------------------------------

void instrCourseMenu(const string &user, const string &courseName)
{
    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << setw(20) << "\t" << courseName << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout<<"\t[1] Assignments\n\t[2] Online Classes\n\t[3] Grading\n\t[4] Learning Materials\n\t[5] List of Students\n\t[6] Return\n";
        cout<<"\tEnter your choice: ";
        int ch; 
		cin>>ch;
        
        if(ch==6)
        {
            return;
        }
        
        system("cls");
        
        if(ch==1)
        {
            instrAssignments(user,courseName);
        }
        
        else if(ch==2)
        {
            instrOnlineClasses(user,courseName);
        }
        
        else if(ch==3)
        {
            instrGradingWithLock(user,courseName);
        }
        
        else if(ch==4)
        {
            instrMaterials(user,courseName);
        }
        
        else if(ch==5)
        {
            viewStudentList(courseName);
        }
        
        else 
		{
		    cout<<"\tInvalid! Press any key...";
			_getch();
		}
    }
}

// -------------------------------------------------------------------------------
//  INSTRUCTOR ADD / REMOVE TEACHING COURSES  (max 1 STEM + 1 Language)
// -------------------------------------------------------------------------------

void instrAddCourses(const string &user)
{
    string myCourses[10]; 
	int myCnt=0;
    string fu,fc;
    ifstream in("instrcoursesdatabase.txt");
    
    while(myCnt<10&&in>>fu>>fc)
    {
        if(fu==user) 
		myCourses[myCnt++]=fc;
    }
    in.close();
    bool hasStem=false,hasLang=false;
    
    for(int i=0;i<myCnt;i++)
	{
	    if(isStem(myCourses[i]))
            {
                hasStem=true;
            }
        
		else
            {
                hasLang=true;
            }
	}

    if(hasStem&&hasLang)
    {
        system("cls");
        cout<<"\n\tYou are already teaching one STEM and one Language course.\n";
        cout<<"\tRemove a course first before adding another.\n";
        cout<<"\tPress any key...";
		_getch();
		return;
    }

    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tAdd Teaching Course" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;

    string allOptions[8]; 
	int optCnt=0;
    
    if(!hasStem)
    {
        string s[4]={"Mathematics","Physics","Chemistry","ComputerScience"};
        cout<<"\tSTEM Courses:\n";
        
        for(int i=0;i<4;i++)
		{
		    cout<<"\t["<<(optCnt+1)<<"] "<<s[i]<<"\n";
			allOptions[optCnt++]=s[i];
		}
		
    }
    if(!hasLang)
    {
        string l[4]={"English","French","German","Malay"};
        cout<<"\tLanguage Courses:\n";
        
        for(int i=0;i<4;i++)
		{
			cout<<"\t["<<(optCnt+1)<<"] "<<l[i]<<"\n";
			allOptions[optCnt++]=l[i];
		}
    }
    
    cout<<"\t["<<(optCnt+1)<<"] Back\n\tEnter your choice: ";
    int ch; 
	cin>>ch;
	
    if(ch==optCnt+1||ch<1||ch>optCnt)
    {
        return;
    }

    string chosen=allOptions[ch-1];
    
    for(int i=0;i<myCnt;i++)
    {
        if(myCourses[i]==chosen)
		{
		    cout<<"\n\tYou are already teaching this course.\n";
        }
        
	    cout<<"\tPress any key...";
	    _getch();
	    return;
	}
    
    if(isStem(chosen)&&hasStem)
	{
	    cout<<"\n\tYou already have a STEM course.\n";
		cout<<"\tPress any key...";
		_getch();
		return;
	}
    
    if(!isStem(chosen)&&hasLang)
	{
	    cout<<"\n\tYou already have a Language course.\n";
		cout<<"\tPress any key...";
		_getch();
		return;
	}

    ofstream out("instrcoursesdatabase.txt",ios::app);
    out<<user<<" "<<chosen<<"\n"; out.close();
    cout<<"\n\tCourse added: "<<chosen<<"\n";
	cout<<"\tPress any key...";
	_getch();
}

void instrRemoveCourses(const string &user)
{
    string myCourses[10]; 
	int myCnt=0;
    string fu,fc;
    ifstream in("instrcoursesdatabase.txt");
    
    while(myCnt<10&&in>>fu>>fc)
    {
        if(fu==user) 
		myCourses[myCnt++]=fc;
    }
    in.close();

    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tRemove Teaching Course" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    
    if(myCnt==0)
	{
	    cout<<"\n\tYou are not teaching any courses.\n";
		cout<<"\tPress any key...";
		_getch();
		return;
	}
	
    for(int i=0;i<myCnt;i++)
    {
        cout<<"\t["<<(i+1)<<"] "<<myCourses[i]<<"\n";
    }
    
    cout<<"\tEnter course number to remove (0 to cancel): ";
    int sel; 
	cin>>sel;
	 
	if(sel<1||sel>myCnt)
    {
        return;
    }
    
    cout<<"\tAre you sure you want to leave \""<<myCourses[sel-1]<<"\"? [1] Yes  [2] No: ";
    int conf; 
	cin>>conf; 
	
	if(conf!=1)
    {
        return;
    }

    string chosen=myCourses[sel-1];
    string allU[100],allC[100]; 
	int allCnt=0;
    ifstream rf("instrcoursesdatabase.txt");
    
    while(rf>>fu>>fc)
	{
		allU[allCnt]=fu;
		allC[allCnt]=fc;
		allCnt++;
	}
    rf.close();
    ofstream tf("instrcoursesdatabase_tmp.txt");
    
    for(int i=0;i<allCnt;i++)
    {
        if(!(allU[i]==user&&allC[i]==chosen)) 
		tf<<allU[i]<<" "<<allC[i]<<"\n";
    }
    
    tf.close();
    remove("instrcoursesdatabase.txt");
    rename("instrcoursesdatabase_tmp.txt","instrcoursesdatabase.txt");
    cout<<"\n\tCourse removed. You may now add a new "<<(isStem(chosen)?"STEM":"Language")<<" course.\n";
    cout<<"\tPress any key...";
	_getch();
}

// -------------------------------------------------------------------------------
//  INSTRUCTOR VIEW PROFILE
// -------------------------------------------------------------------------------

void instrViewProfile(const string &user)
{
    while(true)
    {
        string nameFn="instrname_"+user+".txt", descFn="instrdesc_"+user+".txt";
        string displayName="",desc="";
        ifstream nf(nameFn.c_str());
        
		if(nf.is_open())
		{
			getline(nf,displayName);
			nf.close();
		}
		
        ifstream df(descFn.c_str());
        
		if(df.is_open())
		{
		    getline(df,desc);df.close();
		}
		
        string stemC="",langC="",fu,fc;
        
        ifstream ic("instrcoursesdatabase.txt");
        
        while(ic>>fu>>fc)
        {
            if(fu==user)
			{
				if(isStem(fc))
				stemC=fc;
		    }
		    
		        else
            {
                langC=fc;
            }
		}
        
        ic.close();

        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\t" << user << "'s Profile" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        
        if(!displayName.empty())
        {
            cout<<"\t"<<displayName<<"\n";
        }
        
        if(!desc.empty())
        {
            cout<<"\t"<<desc<<"\n";
        }
        
        cout<<"\n";
        cout<<"\t[1] Teaching Courses\n\t[2] Add Name\n\t[3] Add Description\n\t[4] Return\n";
        cout<<"\tEnter your choice: ";
        int ch; 
		cin>>ch;
        
        if(ch==4)
        {
            return;
        }

        if(ch==1)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tTeaching Courses" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            
            if(stemC.empty()&&langC.empty())
            {
                cout<<"\n\tNot teaching any courses yet.\n";
            }
            
            if(!stemC.empty())
            {
                cout<<"\tSTEM    : "<<stemC<<"\n";
            }
            
            if(!langC.empty())
            {
                cout<<"\tLanguage: "<<langC<<"\n";
            }
            
            cout<<"\n\tPress any key to return...";
			_getch();
        }
        
        else if(ch==2)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAdd Name" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            string newName;
			 cin.ignore();
            cout<<"\tEnter your full name: ";
			 getline(cin,newName);
			  newName=trim(newName);
            cout<<"\n\tWould you like to set your name as \""<<newName<<"\"?\n";
            cout<<"\t[1] Yes\n\t[2] No\n\tEnter choice: ";
            int conf; 
			cin>>conf;
			
            if(conf==1)
			{
				ofstream nfOut(nameFn.c_str());
				nfOut<<newName;
				nfOut.close();
				cout<<"\n\tName saved!\n";
			}
            cout<<"\tPress any key...";
			_getch();
        }
        
        else if(ch==3)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAdd Description" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            string newDesc; 
			cin.ignore();
            cout<<"\tEnter your description: "; 
			getline(cin,newDesc); 
			newDesc=trim(newDesc);
            ofstream dfOut(descFn.c_str()); 
			dfOut<<newDesc; dfOut.close();
            cout<<"\n\tDescription saved!\n"; 
			cout<<"\tPress any key...";
			_getch();
        }
        
        else
		{
			cout<<"\tInvalid! Press any key...";
			_getch();
		}
    }
}

// -------------------------------------------------------------------------------
//  INSTRUCTOR MAIN MENU
// -------------------------------------------------------------------------------

void instructorMenu(bool &loggingIn, string &user)
{
    system("cls");
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout << setfill(' ') << "\t\tWelcome, " << user << "!" << endl;
    cout << "\t" << setfill('*') << setw(50) << " " << endl;
    cout<<"\t[1] View Teaching Courses\n";
    cout<<"\t[2] Add Teaching Courses\n";
    cout<<"\t[3] Remove Teaching Courses\n";
    cout<<"\t[4] View Profile\n";
    cout<<"\t[5] Log Out\n";
    cout<<"\t[6] Exit\n";
    cout<<"\tEnter Your Choice: ";
    int choice; 
	cin>>choice;

    switch(choice)
    {
        case 1:
        {
            string myCourses[10]; 
			int myCnt=0;
            string fu,fc;
            ifstream in("instrcoursesdatabase.txt");
            
            while(myCnt<10&&in>>fu>>fc)
            {
                if(fu==user) 
				myCourses[myCnt++]=fc;
            }
            in.close();
            system("cls");
            
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tYour Teaching Courses" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            
            if(myCnt==0)
            {
                cout<<"\n\tYou are not teaching any courses yet.\n\tAdd courses through [Add Teaching Courses].\n";
            }
            
            for(int i=0;i<myCnt;i++)
            {
                cout<<"\t["<<(i+1)<<"] "<<myCourses[i]<<"\n";
            }
            
            cout<<"\t["<<(myCnt+1)<<"] Return\n\tEnter your choice: ";
            int ch; 
			cin>>ch;
			
            if(ch>=1&&ch<=myCnt)
            {
                instrCourseMenu(user,myCourses[ch-1]);
            }
            break;
        }
        
        case 2: 
		    instrAddCourses(user);    
		    break;
		
        case 3: 
		    instrRemoveCourses(user); 
		    break;
		
        case 4: 
		    instrViewProfile(user);   
		    break;
		
        case 5:
        {
            cout<<"\tWould you like to log out? [1] Yes  [2] No: ";
            int ch; cin>>ch;
            
            if(ch==1)
			{
			    loggingIn=false;
				system("cls");
				cout<<"\tYou have been logged out.\n";
				Sleep(600);
			}
            break;
        }
        
        case 6:
        {
            cout<<"\tWould you like to exit? [1] Yes  [2] No: ";
            int ch; 
			cin>>ch;
			
            if(ch==1)
			{
			    system("cls");
				cout<<"\tSee you soon!\n\tClosing the programme...\n";
				exit(0);
			}
            break;
        }
        
        default:
            cout<<"\tInvalid choice! Press any key to continue...";
            _getch();
    }
}

// -------------------------------------------------------------------------------
//  VIEW STUDENT LIST  (accessible by both students and instructors)
//  Shows all students enrolled in a course, 50 per page.
//  Displays full name (from stuname_<user>.txt) alongside username.
//  Navigation: [N] Next page  [P] Previous page  [R] Return
// -------------------------------------------------------------------------------

void viewStudentList(const string &courseName)
{
    // Collect all enrolled students for this course
    string stuUsers[500];
    int stuTotal = 0;

    string fu, fc;
    ifstream cd("coursesdatabase.txt");
    
    while(cd >> fu >> fc)
    {
        if(fc == courseName && stuTotal < 500)
        {
            stuUsers[stuTotal++] = fu;
        }
    }
    cd.close();

    const int PAGE_SIZE = 50;
    int page = 0;
    int totalPages = (stuTotal == 0) ? 1 : (stuTotal + PAGE_SIZE - 1) / PAGE_SIZE;

    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\tList of Students for " << courseName << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;

        if(stuTotal == 0)
        {
            cout << "\n\tNo students enrolled in this course yet.\n";
        }
        
        else
        {
            cout << "\tPage " << (page + 1) << " of " << totalPages << "\n\n";

            int start = page * PAGE_SIZE;
            int end   = start + PAGE_SIZE;
            if(end > stuTotal) end = stuTotal;

            for(int i = start; i < end; i++)
            {
                // Load display name if available
                string displayName = "";
                ifstream nf(("stuname_" + stuUsers[i] + ".txt").c_str());
                
                if(nf.is_open())
                {
                    getline(nf, displayName);
                    nf.close();
                }

                cout << "\t" << (i - start + 1) << ". " << stuUsers[i];
                if(!displayName.empty())
                
                {
                    cout << "  (" << displayName << ")";
                }
                cout << "\n";
            }
        }

        cout << "\n\t";
        if(page > 0)             cout << "[P] Previous  ";
        if(page < totalPages - 1) cout << "[N] Next  ";
        cout << "[R] Return\n";
        cout << "\tEnter your choice: ";

        string inp;
        cin >> inp;

        // Convert to uppercase for easy comparison
        if(!inp.empty()) inp[0] = toupper(inp[0]);

        if(inp == "R")
        {
            return;
        }
        
        else if(inp == "N" && page < totalPages - 1)
        {
            page++;
        }
        
        else if(inp == "P" && page > 0)
        {
            page--;
        }
        
        else
        {
            cout << "\tInvalid choice! Press any key...";
            _getch();
        }
    }
}

// -------------------------------------------------------------------------------
//  STUDENT VIEW PROFILE
//  Same structure as instructor profile: set full name and description.
//  Files: stuname_<user>.txt  studesc_<user>.txt
// -------------------------------------------------------------------------------

void studentViewProfile(const string &user)
{
    while(true)
    {
        string nameFn = "stuname_" + user + ".txt";
        string descFn = "studesc_" + user + ".txt";
        string displayName = "", desc = "";

        ifstream nf(nameFn.c_str());
        
        if(nf.is_open())
        {
            getline(nf, displayName);
            nf.close();
        }
        ifstream df(descFn.c_str());
        
        if(df.is_open())
        {
            getline(df, desc);
            df.close();
        }

        // Find enrolled courses
        string myCourses[20];
        int myCnt = 0;
        string fu, fc;
        ifstream cd("coursesdatabase.txt");
        
        while(cd >> fu >> fc)
        {
            if(fu == user && myCnt < 20)
            {
                myCourses[myCnt++] = fc;
            }
        }
        cd.close();

        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\t" << user << "'s Profile" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;

        if(!displayName.empty())
        {
            cout << "\t" << displayName << "\n";
        }
        
        if(!desc.empty())
        {
            cout << "\t" << desc << "\n";
        }
        cout << "\n";

        cout << "\t[1] My Courses\n";
        cout << "\t[2] Add Name\n";
        cout << "\t[3] Add Description\n";
        cout << "\t[4] Return\n";
        cout << "\tEnter your choice: ";
        int ch;
        cin >> ch;

        if(ch == 4)
        {
            return;
        }
        
        else if(ch == 1)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tMy Enrolled Courses" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            
            if(myCnt == 0)
            {
                cout << "\n\tNot enrolled in any courses yet.\n";
            }
            
            for(int i = 0; i < myCnt; i++)
            {
                cout << "\t" << (i + 1) << ". " << myCourses[i] << "\n";
            }
            cout << "\n\tPress any key to return...";
            _getch();
        }
        else if(ch == 2)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAdd Name" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            string newName;
            cin.ignore();
            cout << "\tEnter your full name: ";
            getline(cin, newName);
            newName = trim(newName);
            cout << "\n\tWould you like to set your name as \"" << newName << "\"?\n";
            cout << "\t[1] Yes\n\t[2] No\n\tEnter choice: ";
            int conf;
            cin >> conf;
            
            if(conf == 1)
            {
                ofstream nfOut(nameFn.c_str());
                nfOut << newName;
                nfOut.close();
                cout << "\n\tName saved!\n";
            }
            cout << "\tPress any key...";
            _getch();
        }
        
        else if(ch == 3)
        {
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAdd Description" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            string newDesc;
            cin.ignore();
            cout << "\tEnter your description: ";
            getline(cin, newDesc);
            newDesc = trim(newDesc);
            ofstream dfOut(descFn.c_str());
            dfOut << newDesc;
            dfOut.close();
            cout << "\n\tDescription saved!\n";
            cout << "\tPress any key...";
            _getch();
        }
        
        else
        {
            cout << "\tInvalid! Press any key...";
            _getch();
        }
    }
}

// -------------------------------------------------------------------------------
//  INSTRUCTOR GRADING WITH LOCK
//
//  Rules:
//  - Any instructor who teaches the course can grade any enrolled student.
//  - Once a student is graded, only the instructor who graded them can
//    update or remove those grades for that course.
//  - If a different instructor tries to grade a locked student, they are
//    told who owns the grades and blocked.
//  - The owning instructor can remove grades (clearing the lock).
//
//  Lock file: gradelock_<student>_<course>.txt  contains: <instructorUsername>
//  Grade file: grades_<student>_<course>.txt    contains: <asgn> <midterm> <finals>
// -------------------------------------------------------------------------------

void instrGradingWithLock(const string &instrUser, const string &courseName)
{
    while(true)
    {
        system("cls");
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << setfill(' ') << "\t\tGrading (" << courseName << ")" << endl;
        cout << "\t" << setfill('*') << setw(50) << " " << endl;
        cout << "\t[1] Enter/Update Grades\n\t[2] View All Grades\n\t[3] Remove Grades\n\t[4] Return\n";
        cout << "\tEnter your choice: ";
        int ch;
        cin >> ch;

        if(ch == 4)
        {
            return;
        }

        // Build enrolled student list
        string stuList[100];
        int    stuCnt = 0;
        string su, sp2, sr;
        ifstream db("database.txt");
        
        while(db >> su >> sp2 >> sr)
        {
            if(sr != "student")
            {
                continue;
            }
            string fu, fc;
            bool enrolled = false;
            ifstream cd("coursesdatabase.txt");
            while(cd >> fu >> fc)
            {
                if(fu == su && fc == courseName)
                {
                    enrolled = true;
                    break;
                }
            }
            cd.close();
            
            if(enrolled)
            {
                stuList[stuCnt++] = su;
            }
        }
        db.close();

        if(stuCnt == 0)
        {
            cout << "\n\tNo enrolled students.\n";
            cout << "\tPress any key...";
            _getch();
            continue;
        }

        if(ch == 1)
        {
            // Enter / update grades
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tSelect Student" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            for(int i = 0; i < stuCnt; i++)
            {
                // Show lock status
                string lockOwner = "";
                ifstream lf(("gradelock_" + stuList[i] + "_" + courseName + ".txt").c_str());
                
                if(lf.is_open())
                {
                    getline(lf, lockOwner);
                    lf.close();
                }
                
                cout << "\t[" << (i + 1) << "] " << stuList[i];
                
                if(!lockOwner.empty() && lockOwner != instrUser)
                {
                    cout << "  [locked by " << lockOwner << "]";
                }
                cout << "\n";
            }
            cout << "\tEnter choice (0 to cancel): ";
            int sel;
            cin >> sel;

            if(sel < 1 || sel > stuCnt)
            {
                continue;
            }
            string ts = stuList[sel - 1];

            // Check lock
            string lockOwner = "";
            ifstream lf(("gradelock_" + ts + "_" + courseName + ".txt").c_str());
            
            if(lf.is_open())
            {
                getline(lf, lockOwner);
                lf.close();
            }

            if(!lockOwner.empty() && lockOwner != instrUser)
            {
                system("cls");
                cout << "\t" << setfill('*') << setw(50) << " " << endl;
                cout << setfill(' ') << "\t\tAccess Denied" << endl;
                cout << "\t" << setfill('*') << setw(50) << " " << endl;
                cout << "\n\tThis student's grades are locked by instructor: " << lockOwner << "\n";
                cout << "\tOnly " << lockOwner << " can update or remove these grades.\n";
                cout << "\n\tPress any key to return...";
                _getch();
                continue;
            }

            // Load existing grades
            string gfn = "grades_" + ts + "_" + courseName + ".txt";
            double a = 0, m = 0, fn = 0;
            ifstream gf(gfn.c_str());
            
            if(gf.is_open())
            {
                gf >> a >> m >> fn;
                gf.close();
            }

            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tGrades for " << ts << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << "\tCurrent: Assignment=" << a << "/20  Midterm=" << m << "/50  Finals=" << fn << "/100\n\n";

            cout << "\tAssignment marks (out of 20): ";
            cin >> a;
            
            if(a < 0) 
			a = 0;
			
            if(a > 20) 
			a = 20;

            cout << "\tMidterm marks   (out of 50): ";
            cin >> m;
            
            if(m < 0) 
			m = 0;
			
            if(m > 50) 
			m = 50;

            cout << "\tFinals marks    (out of 100): ";
            cin >> fn;
            
            if(fn < 0) 
			fn = 0;
			
            if(fn > 100) 
			fn = 100;

            double mw = (m / 50.0) * 20.0;
            double fw = (fn / 100.0) * 60.0;
            double tot = a + mw + fw;
            cout << "\n\tCalculated Total: " << fixed << setprecision(1) << tot << "/100\n";
            cout << "\t[1] Save  [2] Cancel\n\tEnter choice: ";
            int conf;
            cin >> conf;

            if(conf == 1)
            {
                // Save grades
                ofstream gfOut(gfn.c_str());
                gfOut << a << " " << m << " " << fn << "\n";
                gfOut.close();

                // Set lock to this instructor
                ofstream lfOut(("gradelock_" + ts + "_" + courseName + ".txt").c_str());
                lfOut << instrUser;
                lfOut.close();

                cout << "\n\tGrades saved!\n";
            }
            cout << "\tPress any key...";
            _getch();
        }
        
        else if(ch == 2)
        {
            // View all grades
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tAll Grades (" << courseName << ")" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << setw(16) << "Student" << setw(8) << "Asgn" << setw(8) << "Mdtm" << setw(8) << "Fnls" << setw(8) << "Total" << setw(6) << "Grade" << setw(14) << "Graded By\n";
            cout << "\t" << string(60, '-') << "\n";

            for(int i = 0; i < stuCnt; i++)
            {
                double a = 0, m = 0, fn = 0;
                ifstream gf(("grades_" + stuList[i] + "_" + courseName + ".txt").c_str());
                
                if(gf.is_open())
                {
                    gf >> a >> m >> fn;
                    gf.close();
                }
                double mw = (m / 50.0) * 20.0;
                double fw = (fn / 100.0) * 60.0;
                double tot = a + mw + fw;
                string grade;
                
                if(tot >= 80)      
				grade = "A";
				
                else if(tot >= 70) 
				grade = "B";
				
                else if(tot >= 60) 
				grade = "C";
				
                else if(tot >= 50) 
				grade = "D";
				
                else               
				grade = "F";

                string lockOwner = "-";
                ifstream lf(("gradelock_" + stuList[i] + "_" + courseName + ".txt").c_str());
                
                if(lf.is_open())
                {
                    getline(lf, lockOwner);
                    lf.close();
                }

                cout << "\t" << setw(16) << stuList[i]
                     << setw(8) << a << setw(8) << m << setw(8) << fn
                     << setw(8) << fixed << setprecision(1) << tot
                     << setw(6) << grade << setw(14) << lockOwner << "\n";
            }
            cout << "\n\tPress any key to return...";
            _getch();
        }
        
        else if(ch == 3)
        {
            // Remove grades (clear lock) — only the lock owner can do this
            system("cls");
            cout << "\t" << setfill('*') << setw(50) << " " << endl;
            cout << setfill(' ') << "\t\tRemove Grades" << endl;
            cout << "\t" << setfill('*') << setw(50) << " " << endl;

            // Show only students whose grades are locked by this instructor
            string myLocked[100];
            int myLockedCnt = 0;
            
            for(int i = 0; i < stuCnt; i++)
            {
                string lockOwner = "";
                ifstream lf(("gradelock_" + stuList[i] + "_" + courseName + ".txt").c_str());
                
                if(lf.is_open())
                {
                    getline(lf, lockOwner);
                    lf.close();
                }
                
                if(lockOwner == instrUser)
                {
                    cout << "\t[" << (myLockedCnt + 1) << "] " << stuList[i] << "\n";
                    myLocked[myLockedCnt++] = stuList[i];
                }
            }

            if(myLockedCnt == 0)
            {
                cout << "\n\tYou have not graded any students in this course.\n";
                cout << "\tPress any key...";
                _getch();
                continue;
            }

            cout << "\tEnter student number to remove grades (0 to cancel): ";
            int sel;
            cin >> sel;
            
            if(sel < 1 || sel > myLockedCnt)
            {
                continue;
            }

            string ts = myLocked[sel - 1];
            cout << "\tAre you sure you want to remove grades for " << ts << "? [1] Yes  [2] No: ";
            int conf;
            cin >> conf;
            
            if(conf != 1)
            {
                continue;
            }

            // Delete grade file and lock file
            remove(("grades_"     + ts + "_" + courseName + ".txt").c_str());
            remove(("gradelock_"  + ts + "_" + courseName + ".txt").c_str());
            cout << "\n\tGrades removed. " << ts << " can now be graded by any instructor.\n";
            cout << "\tPress any key...";
            _getch();
        }
        
        else
        {
            cout << "\tInvalid! Press any key...";
            _getch();
        }
    }
}
