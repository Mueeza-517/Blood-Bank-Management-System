#include <iostream>
#include <conio.h>
#include <windows.h>
#include <fstream>
using namespace std;
void gotoxy(int, int);
void header();

void logout();
void login();

/* enter data */
void register_patients();
void registers_donors();
void register_managers();
void register_staff();
void register_doctors();
void register_admins();

/* view data */
void view_patients();
void view_donors();
void view_managers();
void view_staff();
void view_doctors();
void view_admins();
void retrive_donors();

/* validation */
bool isEmailValidate(string);
bool isAgeValidate(string);
bool ischeckgender(string);
bool checkbloodgroup(string);
bool isNameValidate(string);
bool isPhoneNumberValidate(string);
bool isUsernameValidate(string);
bool isPasswordValidate(string);
bool isPatientAgeValidate(string);
bool isDisAndSpecValidate(string);
bool isValidDate(string);

/*  delete data*/
void delete_patients(int);
void delete_donors(int);
void delete_managers(int);
void delete_staff(int);
void delete_doctors(int);
void delete_admin(int);

/* update data */
void update_patients(int);
void update_donors(int);
void update_managers(int);
void update_staff(int);
void update_doctors(int);
void update_admin(int);

/* all menu */
void adminMenu();
void managerMenu();
void doctorMenu();
void staffMenu();
void menu();

void loadData();
void storeData();

const int size = 5; // amount of data to be stored

/* admin data */
//0. name | 1. username | 2. password | 3. reg-date
string admin[4][size];
int admins_count = 1;

/* donors data */
string donor_name[size], donor_phone[size], donor_age[size], donor_gender[size], donor_mail[size], donor_blood[size], donor_reg_date[size];
int donors_count = 0;

/* patients data */
string patient_name[size], patient_phone[size], patient_age[size], patient_gender[size], patient_mail[size], patient_blood[size], patient_disease[size], patient_reg_date[size];
int patients_count = 0;

/* managers data */
string manager_name[size], manager_username[size], manager_password[size], manager_gender[size], manager_mail[size], manager_phone[size], manager_reg_date[size];
int managers_count = 0;

/* staff data */
string staff_name[size], staff_username[size], staff_password[size], staff_gender[size], staff_mail[size], staff_phone[size], staff_reg_date[size];
int staff_count = 0;

/* doctors data */
string doctor_name[size], doctor_username[size], doctor_password[size], doctor_gender[size], doctor_mail[size], doctor_phone[size], doctor_age[size], doctor_speciality[size], doctor_reg_date[size];
int doctors_count = 0;

string role;

main()
{
  admin[0][0] = "ADMIN";
  admin[0][1] = "admin";
  admin[0][2] = "password";
  admin[0][3] = "2024-11-16";

  storeData();
  loadData();
  login();
}

void header()
{
  system("cls");
  cout << "___.    .__                       .___                    __           " << endl;
  cout << "\\_ |__  |  |    ____    ____    __| _/    ____    ____  _/  |_        " << endl;
  cout << " | __ \\ |  |   /  _ \\  /  _ \\  / __ |    /    \\ _/ __ \\ \\   __\\ " << endl;
  cout << " | \\_\\ \\|  |__(  <_> )(  <_> )/ /_/ |   |   |  \\\\  ___/  |  |     " << endl;
  cout << " |___  /|____/ \\____/  \\____/ \\____ |   |___|  / \\___  > |__|      " << endl;
  cout << "     \\/                            \\/        \\/      \\/            " << endl;
  cout << " _________________________________________________________________      " << endl;
  cout << "|                                                                 |     " << endl;
  cout << "|       DIGITAL   BLOOD   BANK   MANAGEMENET   SYSTEM             |     " << endl;
  cout << "|_________________________________________________________________|     " << endl;
  cout << endl;
  cout << endl;
}

void login()
{
  header();
  cout << "--------------------------------------------------------------" << endl;
  cout << "|                           LOGIN                            |" << endl;
  cout << "--------------------------------------------------------------" << endl;
  string option, choice;
  cout << "1.SignIn with your already existing account" << endl;
  cout << "2.Exit the app" << endl;
  cout << "3.search donor" << endl;
  cout << "Enter the option:";
  cin >> option;
  if (option == "1")
  {
    string name, password;
    cout << "Enter your username:";
    cin.ignore();
    getline(cin, name);
    cout << "Enter your password:";
    getline(cin, password);
    for (int idx = 0; idx < admins_count; idx++)
    {
      if (admin[idx][1] == name && admin[idx][2] == password)
      {
        cout << "you are Signed in :" << endl;
        role = "admin";
        system("pause");
        menu();
      }
    }
    for (int idx = 0; idx < managers_count; idx++)
    {
      if (manager_username[idx] == name && manager_password[idx] == password)
      {
        cout << "you are Signed in :" << endl;
        role = "manager";
        system("pause");
        menu();
      }
    }
    for (int idx = 0; idx < staff_count; idx++)
    {
      if (staff_username[idx] == name && staff_password[idx] == password)
      {
        cout << "you are Signed in :" << endl;
        role = "staff";
        system("pause");
        menu();
      }
    }
    for (int idx = 0; idx < doctors_count; idx++)
    {
      if (doctor_username[idx] == name && doctor_password[idx] == password)
      {
        cout << "you are Signed in :" << endl;
        role = "doctor";
        system("pause");
        menu();
      }
    }

    cout << "Invalid username password !";
    system("pause");
    login();
  }
  else if (option == "2")
    exit(0);
  else if (option == "3")
  {
    retrive_donors();
    login();
  }
  else
  {
    cout << "Invalid Option";
    system("pause");
    login();
  }
}
void menu()
{
  if (role == "admin")
    adminMenu();
  else if (role == "manager")
    managerMenu();
  else if (role == "doctor")
    doctorMenu();
  else if (role == "staff")
    staffMenu();
}

void adminMenu()
{
  system("cls");
  header();
  string option;
  cout << "-----------------ADMIN MENU-----------------" << endl;
  cout << endl;
  cout << "------------- Enter Data -------------";
  cout << endl;
  cout << "1. Register a New Patient" << endl;
  cout << "2. Register a New Donor" << endl;
  cout << "3. Register a New Manager" << endl;
  cout << "4. Register a New Staff Memeber" << endl;
  cout << "5. Register a New Doctor" << endl;
  cout << "6. Register a New Admin" << endl;
  cout << endl;
  cout << "------------- View Data -------------";
  cout << endl;
  cout << "7. View All Patients" << endl;
  cout << "8. View All Donors" << endl;
  cout << "9. View All Managers" << endl;
  cout << "10.View All Staff Memeber" << endl;
  cout << "11.View All Doctors" << endl;
  cout << "12.View All Admins" << endl;
  cout << "------------- LOGOUT -------------" << endl;
  cout << "99.Logout" << endl;
  cout << "your option :";
  cin >> option;
  if (option == "1")
    register_patients();
  else if (option == "2")
    registers_donors();
  else if (option == "3")
    register_managers();
  else if (option == "4")
    register_staff();
  else if (option == "5")
    register_doctors();
  else if (option == "6")
    register_admins();
  else if (option == "7")
    view_patients();
  else if (option == "8")
    view_donors();
  else if (option == "9")
    view_managers();
  else if (option == "10")
    view_staff();
  else if (option == "11")
    view_doctors();
  else if (option == "12")
    view_admins();
  else if (option == "99")
    logout();
  else
  {
    cout << "Invalid option" << endl;
    system("pause");
    menu();
  }
}

void managerMenu()
{
  system("cls");
  header();
  string option;
  cout << "-----------------Manager Menu-----------------" << endl;
  cout << endl;
  cout << "------------- Enter Data -------------";
  cout << endl;
  cout << "1. Register a New Patient" << endl;
  cout << "2. Register a New Donor" << endl;
  cout << "3. Register a New Staff Memeber" << endl;
  cout << "4. Register a New Doctor" << endl;
  cout << endl;
  cout << "------------- View Data -------------";
  cout << endl;
  cout << "5. View All Patients" << endl;
  cout << "6. View All Donors" << endl;
  cout << "7.View All Staff Memeber" << endl;
  cout << "8.View All Doctors" << endl;
  cout << "------------- LOGOUT -------------" << endl;
  cout << "99.Logout" << endl;
  cout << "your option :";
  cin >> option;
  if (option == "1")
    register_patients();
  else if (option == "2")
    registers_donors();
  else if (option == "3")
    register_staff();
  else if (option == "4")
    register_doctors();
  else if (option == "5")
    view_patients();
  else if (option == "6")
    view_donors();
  else if (option == "7")
    view_staff();
  else if (option == "8")
    view_doctors();
  else if (option == "99")
    logout();
  else
  {
    cout << "Invalid option" << endl;
    system("pause");
    menu();
  }
}

void doctorMenu()
{
  system("cls");
  header();
  string option;
  cout << "-----------------Doctor Menu-----------------" << endl;
  cout << endl;
  cout << "------------- Enter Data -------------";
  cout << endl;
  cout << "1. Register a New Patient" << endl;
  cout << "2. Register a New Donor" << endl;
  cout << "3. Register a New Staff Memeber" << endl;
  cout << endl;
  cout << "------------- View Data -------------";
  cout << endl;
  cout << "4. View All Patients" << endl;
  cout << "5. View All Donors" << endl;
  cout << "6.View All Staff Memeber" << endl;
  cout << "------------- LOGOUT -------------" << endl;
  cout << "99.Logout" << endl;
  cout << "your option :";
  cin >> option;
  if (option == "1")
    register_patients();
  else if (option == "2")
    registers_donors();
  else if (option == "3")
    register_staff();
  else if (option == "4")
    view_patients();
  else if (option == "5")
    view_donors();
  else if (option == "6")
    view_staff();
  else if (option == "99")
    logout();
  else
  {
    cout << "Invalid option" << endl;
    system("pause");
    menu();
  }
}

void staffMenu()
{
  system("cls");
  header();
  string option;
  cout << "-----------------Staff Menu-----------------" << endl;
  cout << endl;
  cout << "------------- Enter Data -------------";
  cout << endl;
  cout << "1. Register a New Patient" << endl;
  cout << "2. Register a New Donor" << endl;
  cout << endl;
  cout << "------------- View Data -------------";
  cout << endl;
  cout << "3. View All Patients" << endl;
  cout << "4. View All Donors" << endl;
  cout << "------------- LOGOUT -------------" << endl;
  cout << "99.Logout" << endl;
  cout << "your option :";
  cin >> option;
  if (option == "1")
    register_patients();
  else if (option == "2")
    registers_donors();
  else if (option == "3")
    view_patients();
  else if (option == "4")
    view_donors();
  else if (option == "99")
    logout();
  else
  {
    cout << "Invalid option" << endl;
    system("pause");
    menu();
  }
}

void logout()
{
  role = "";
  login();
}

void register_patients()
{
  header();
  gotoxy(0, 14);
  cout << "Enter Patient's Name : ";
  cin.ignore();
  gotoxy(60, 14);
  getline(cin, patient_name[patients_count]);

  while (!isNameValidate(patient_name[patients_count]))
  {
    gotoxy(60, 14);
    cout << "                         ";
    gotoxy(60, 14);
    getline(cin, patient_name[patients_count]);
  }
  gotoxy(0, 16);
  cout << "Enter Patient's Phone Number (without dashes): ";
  gotoxy(60, 16);
  getline(cin, patient_phone[patients_count]);

  while (!isPhoneNumberValidate(patient_phone[patients_count]))
  {
    gotoxy(60, 16);
    cout << "                          ";
    gotoxy(60, 16);
    getline(cin, patient_phone[patients_count]);
  }

  gotoxy(0, 18);
  cout << "Enter Patient's Email : ";
  gotoxy(60, 18);
  getline(cin, patient_mail[patients_count]);

  while (!isEmailValidate(patient_mail[patients_count]))
  {
    gotoxy(60, 18);
    cout << "                                              ";
    gotoxy(60, 18);
    getline(cin, patient_mail[patients_count]);
  }

  gotoxy(0, 20);
  cout << "Enter Patient's patients's Age : ";
  gotoxy(60, 20);
  getline(cin, patient_age[patients_count]);

  while (!isPatientAgeValidate(patient_age[patients_count]))
  {
    gotoxy(60, 20);
    cout << "                                ";
    gotoxy(60, 20);
    getline(cin, patient_age[patients_count]);
  }
  gotoxy(0, 22);
  cout << "Enter Patient's Gender (M/F): ";
  gotoxy(60, 22);
  getline(cin, patient_gender[patients_count]);

  while (!ischeckgender(patient_gender[patients_count]))
  {
    gotoxy(60, 22);
    cout << "                                 ";
    gotoxy(60, 22);
    getline(cin, patient_gender[patients_count]);
  }
  gotoxy(0, 24);
  cout << "Enter Patient's Blood Group : ";
  gotoxy(60, 24);
  getline(cin, patient_blood[patients_count]);

  while (!checkbloodgroup(patient_blood[patients_count]))
  {
    gotoxy(60, 24);
    cout << "                            ";
    gotoxy(60, 24);
    getline(cin, patient_blood[patients_count]);
  }

  gotoxy(0, 26);
  cout << "Enter Patient's Disease : ";
  gotoxy(60, 26);
  getline(cin, patient_disease[patients_count]);

  while (!isDisAndSpecValidate(patient_disease[patients_count]))
  {
    gotoxy(60, 26);
    cout << "                                                 ";
    gotoxy(60, 26);
    getline(cin, patient_disease[patients_count]);
  }
  gotoxy(0, 28);
  cout << "Enter Patient's Registeration Date : ";
  gotoxy(60, 28);
  getline(cin, patient_reg_date[patients_count]);

  while (!isValidDate(patient_reg_date[patients_count]))
  {
    gotoxy(60, 28);
    cout << "                                                 ";
    gotoxy(60, 28);
    getline(cin, patient_reg_date[patients_count]);
  }
  cout << endl
       << "----------------------- Patient is Admitted Successfully ---------------------" << endl;
  patients_count++;
  system("pause");
  menu();
}

void registers_donors()
{
  header();
  gotoxy(0, 14);
  cout << "Enter Donor's Name : ";
  cin.ignore();
  gotoxy(60, 14);
  getline(cin, donor_name[donors_count]);

  while (!isNameValidate(donor_name[donors_count]))
  {
    gotoxy(60, 14);
    cout << "                               ";
    gotoxy(60, 14);
    getline(cin, donor_name[donors_count]);
  }
  gotoxy(0, 16);
  cout << "Enter Donor's Phone Number (without dashes): ";
  gotoxy(60, 16);
  getline(cin, donor_phone[donors_count]);

  while (!isPhoneNumberValidate(donor_phone[donors_count]))
  {
    gotoxy(60, 16);
    cout << "                          ";
    gotoxy(60, 16);
    getline(cin, donor_phone[donors_count]);
  }
  gotoxy(0, 18);
  cout << "Enter Donor's Email : ";
  gotoxy(60, 18);
  getline(cin, donor_mail[donors_count]);
  while (!isEmailValidate(donor_mail[donors_count]))
  {
    gotoxy(60, 18);
    cout << "                         ";
    gotoxy(60, 18);
    getline(cin, donor_mail[donors_count]);
  }
  gotoxy(0, 20);
  cout << "Enter Donor's donors's Age : ";
  gotoxy(60, 20);
  getline(cin, donor_age[donors_count]);

  while (!isAgeValidate(donor_age[donors_count]))
  {
    gotoxy(60, 20);
    cout << "                              ";
    gotoxy(60, 20);
    getline(cin, donor_age[donors_count]);
  }
  gotoxy(0, 22);
  cout << "Enter Donor's Gender (M/F): ";
  gotoxy(60, 22);
  getline(cin, donor_gender[donors_count]);

  while (!ischeckgender(donor_gender[donors_count]))
  {
    gotoxy(60, 22);
    cout << "                                  ";
    gotoxy(60, 22);
    getline(cin, donor_gender[donors_count]);
  }
  gotoxy(0, 24);
  cout << "Enter Donor's Blood Group : ";
  gotoxy(60, 24);
  getline(cin, donor_blood[donors_count]);

  while (!checkbloodgroup(donor_blood[donors_count]))
  {
    gotoxy(60, 24);
    cout << "                            ";
    gotoxy(60, 24);
    getline(cin, donor_blood[donors_count]);
  }
  gotoxy(0, 26);
  cout << "Enter Donor's Registeration Date : ";
  gotoxy(60, 26);
  getline(cin, donor_reg_date[donors_count]);

  while (!isValidDate(donor_reg_date[donors_count]))
  {
    gotoxy(60, 26);
    cout << "                                                 ";
    gotoxy(60, 26);
    getline(cin, donor_reg_date[donors_count]);
  }
  cout << endl
       << "----------------------- Donor is Registered Successfully ---------------------" << endl;

  donors_count++;
  system("pause");
  menu();
}

void register_managers()
{
  header();
  gotoxy(0, 14);
  cout << "Enter Manager's Name : ";
  cin.ignore();
  gotoxy(60, 14);
  getline(cin, manager_name[managers_count]);

  while (!isNameValidate(manager_name[managers_count]))
  {
    gotoxy(60, 14);
    cout << "                               ";
    gotoxy(60, 14);
    getline(cin, manager_name[managers_count]);
  }
  gotoxy(0, 16);
  cout << "Enter Manager's Username (5 to 10): ";
  gotoxy(60, 16);
  getline(cin, manager_username[managers_count]);

  while (!isUsernameValidate(manager_username[managers_count]))
  {
    gotoxy(60, 16);
    cout << "                                           ";
    gotoxy(60, 16);
    getline(cin, manager_username[managers_count]);
  }
  gotoxy(0, 18);
  cout << "Enter Manager's Password : ";
  gotoxy(60, 18);
  getline(cin, manager_password[managers_count]);

  while (!isPasswordValidate(manager_password[managers_count]))
  {
    gotoxy(60, 18);
    cout << "                                     ";
    gotoxy(60, 18);
    getline(cin, (manager_password[managers_count]));
  }
  gotoxy(0, 20);
  cout << "Enter Manager's Phone Number : ";
  gotoxy(60, 20);
  getline(cin, manager_phone[managers_count]);

  while (!isPhoneNumberValidate(manager_phone[managers_count]))
  {
    gotoxy(60, 20);
    cout << "                          ";
    gotoxy(60, 20);
    getline(cin, manager_phone[managers_count]);
  }

  gotoxy(0, 22);
  cout << "Enter Manager's Email : ";
  gotoxy(60, 22);
  getline(cin, manager_mail[managers_count]);

  while (!isEmailValidate(manager_mail[managers_count]))
  {
    gotoxy(60, 22);
    cout << "                                ";
    gotoxy(60, 22);
    getline(cin, manager_mail[managers_count]);
  }

  gotoxy(0, 24);
  cout << "Enter Manager's Gender (M/F): ";
  gotoxy(60, 24);
  getline(cin, manager_gender[managers_count]);

  while (!ischeckgender(manager_gender[managers_count]))
  {
    gotoxy(60, 24);
    cout << "                                  ";
    gotoxy(60, 24);
    getline(cin, manager_gender[managers_count]);
  }
  gotoxy(0, 26);
  cout << "Enter Manager's Registeration Date : ";
  gotoxy(60, 26);
  getline(cin, manager_reg_date[managers_count]);

  while (!isValidDate(manager_reg_date[managers_count]))
  {
    gotoxy(60, 26);
    cout << "                                                 ";
    gotoxy(60, 26);
    getline(cin, manager_reg_date[managers_count]);
  }
  cout << endl
       << "----------------------- Manager is Added Successfully ---------------------" << endl;

  managers_count++;
  system("pause");
  menu();
}

void register_staff()
{
  header();
  gotoxy(0, 14);
  cout << "Enter Staff Members's Name : ";
  cin.ignore();
  gotoxy(60, 14);
  getline(cin, staff_name[staff_count]);

  while (!isNameValidate(staff_name[staff_count]))
  {
    gotoxy(60, 14);
    cout << "                               ";
    gotoxy(60, 14);
    getline(cin, staff_name[staff_count]);
  }
  gotoxy(0, 16);
  cout << "Enter Staff Members's Username (5 to 10): ";
  gotoxy(60, 16);
  getline(cin, staff_username[staff_count]);

  while (!isUsernameValidate(staff_username[staff_count]))
  {
    gotoxy(60, 16);
    cout << "                                           ";
    gotoxy(60, 16);
    getline(cin, staff_username[staff_count]);
  }
  gotoxy(0, 18);
  cout << "Enter Staff Members's Password : ";
  gotoxy(60, 18);
  getline(cin, staff_password[staff_count]);

  while (!isPasswordValidate(staff_password[staff_count]))
  {
    gotoxy(60, 18);
    cout << "                                     ";
    gotoxy(60, 18);
    getline(cin, (staff_password[staff_count]));
  }
  gotoxy(0, 20);
  cout << "Enter Staff Members's Phone Number (without dashes): ";
  gotoxy(60, 20);
  getline(cin, staff_phone[staff_count]);

  while (!isPhoneNumberValidate(staff_phone[staff_count]))
  {
    gotoxy(60, 20);
    cout << "                          ";
    gotoxy(60, 20);
    getline(cin, staff_phone[staff_count]);
  }
  gotoxy(0, 22);
  cout << "Enter Staff Members's Email : ";
  gotoxy(60, 22);
  getline(cin, staff_mail[staff_count]);

  while (!isEmailValidate(staff_mail[staff_count]))
  {
    gotoxy(60, 22);
    cout << "                            ";
    gotoxy(60, 22);
    getline(cin, (staff_mail[staff_count]));
  }
  gotoxy(0, 24);
  cout << "Enter Staff Members's Gender (M/F): ";
  gotoxy(60, 24);
  cin >> staff_gender[staff_count];

  while (!ischeckgender(staff_gender[staff_count]))
  {
    gotoxy(60, 24);
    cout << "                                  ";
    gotoxy(60, 24);
    getline(cin, staff_gender[staff_count]);
  }
  gotoxy(0, 26);
  cout << "Enter Staff Members's Registeration Date : ";
  gotoxy(60, 26);
  getline(cin, staff_reg_date[staff_count]);

  while (!isValidDate(staff_reg_date[staff_count]))
  {
    gotoxy(60, 26);
    cout << "                                                 ";
    gotoxy(60, 26);
    getline(cin, staff_reg_date[staff_count]);
  }
  cout << endl
       << "------------------- Staff Member is Added Successfully ------------------" << endl;
  staff_count++;
  system("pause");
  menu();
}

void register_doctors()
{
  header();
  gotoxy(0, 14);
  cout << "Enter Doctor's Name : ";
  cin.ignore();
  gotoxy(60, 14);
  getline(cin, doctor_name[doctors_count]);

  while (!isNameValidate(doctor_name[doctors_count]))
  {
    gotoxy(60, 14);
    cout << "                               ";
    gotoxy(60, 14);
    getline(cin, doctor_name[doctors_count]);
  }
  gotoxy(0, 16);
  cout << "Enter Doctor's Username (5 to 10): ";
  gotoxy(60, 16);
  getline(cin, doctor_username[doctors_count]);

  while (!isUsernameValidate(doctor_username[doctors_count]))
  {
    gotoxy(60, 16);
    cout << "                                           ";
    gotoxy(60, 16);
    getline(cin, doctor_username[doctors_count]);
  }
  gotoxy(0, 18);
  cout << "Enter Doctor's Password : ";
  gotoxy(60, 18);
  getline(cin, doctor_password[doctors_count]);

  while (!isPasswordValidate(doctor_password[doctors_count]))
  {
    gotoxy(60, 18);
    cout << "                                     ";
    gotoxy(60, 18);
    getline(cin, (doctor_password[doctors_count]));
  }
  gotoxy(0, 20);
  cout << "Enter Doctor's Phone Number (without dashes): ";
  gotoxy(60, 20);
  getline(cin, doctor_phone[doctors_count]);

  while (!isPhoneNumberValidate(doctor_phone[doctors_count]))
  {
    gotoxy(60, 20);
    cout << "                                  ";
    gotoxy(60, 20);
    getline(cin, doctor_phone[doctors_count]);
  }
  gotoxy(0, 22);
  cout << "Enter Doctor's Email : ";
  gotoxy(60, 22);
  getline(cin, doctor_mail[doctors_count]);

  while (!isEmailValidate(doctor_mail[doctors_count]))
  {
    gotoxy(60, 22);
    cout << "                                          ";
    gotoxy(60, 22);
    getline(cin, doctor_mail[doctors_count]);
  }
  gotoxy(0, 24);
  cout << "Enter Doctor's Gender (M/F): ";
  gotoxy(60, 24);
  getline(cin, doctor_gender[doctors_count]);

  while (!ischeckgender(doctor_gender[doctors_count]))
  {
    gotoxy(60, 24);
    cout << "                                  ";
    gotoxy(60, 24);
    getline(cin, doctor_gender[doctors_count]);
  }
  gotoxy(0, 26);
  cout << "Enter Doctor's Age : ";
  gotoxy(60, 26);
  getline(cin, doctor_age[doctors_count]);

  while (!isAgeValidate(doctor_age[doctors_count]))
  {
    gotoxy(60, 26);
    cout << "                              ";
    gotoxy(60, 26);
    getline(cin, doctor_age[doctors_count]);
  }
  gotoxy(0, 28);
  cout << "Enter Doctor's Speciality : ";
  gotoxy(60, 28);
  getline(cin, doctor_speciality[doctors_count]);

  while (!isDisAndSpecValidate(doctor_speciality[doctors_count]))
  {
    gotoxy(60, 28);
    cout << "                                                 ";
    gotoxy(60, 28);
    getline(cin, doctor_speciality[doctors_count]);
  }
  gotoxy(0, 30);
  cout << "Enter Doctor's Registeration Date : ";
  gotoxy(60, 30);
  getline(cin, doctor_reg_date[doctors_count]);

  while (!isValidDate(doctor_reg_date[doctors_count]))
  {
    gotoxy(60, 30);
    cout << "                                                 ";
    gotoxy(60, 30);
    getline(cin, doctor_reg_date[doctors_count]);
  }
  cout << endl
       << "-------------------- Doctor is Added Successfully ------------------" << endl;
  doctors_count++;
  system("pause");
  menu();
}

void register_admins()
{
  header();
  gotoxy(0, 12);
  cout << "Enter Admin's name:";
  gotoxy(60, 12);
  getline(cin, admin[admins_count][0]);

  while (!isNameValidate(admin[admins_count][0]))
  {
    gotoxy(60, 12);
    cout << "                              ";
    gotoxy(60, 12);
    getline(cin, admin[admins_count][0]);
  }
  gotoxy(0, 14);
  cout << "Enter Admin's username (5 to 10):";
  gotoxy(60, 14);
  getline(cin, admin[admins_count][1]);

  while (!isUsernameValidate(admin[admins_count][1]))
  {
    gotoxy(60, 14);
    cout << "                                           ";
    gotoxy(60, 14);
    getline(cin, admin[admins_count][1]);
  }
  gotoxy(0, 16);
  cout << "Enter Admin's password:";
  gotoxy(60, 16);
  getline(cin, admin[admins_count][2]);

  while (!isPasswordValidate(admin[admins_count][2]))
  {
    gotoxy(60, 16);
    cout << "                                     ";
    gotoxy(60, 16);
    getline(cin, (admin[admins_count][2]));
  }
  gotoxy(0, 18);
  cout << "Enter Admin's Registeration Date:";
  gotoxy(60, 18);
  getline(cin, admin[admins_count][3]);

  while (!isValidDate(admin[admins_count][3]))
  {
    gotoxy(60, 18);
    cout << "                                                 ";
    gotoxy(60, 18);
    getline(cin, admin[admins_count][3]);
  }
  cout << endl
       << "------------------ Admin is Added Successfully -----------------" << endl;
  admins_count++;
  storeData();
  system("pause");
  menu();
}

void view_patients()
{
  header();
  cout << "--------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  cout << "                                                                   Registered patient                                                                    " << endl;
  cout << "-----------------------------------------------------------------------------------------------------------=--------------------------------" << endl;
  gotoxy(0, 16);
  cout << "Sr";
  gotoxy(5, 16);
  cout << "Name";
  gotoxy(20, 16);
  cout << "phone number";
  gotoxy(40, 16);
  cout << "Email";
  gotoxy(70, 16);
  cout << "Age";
  gotoxy(80, 16);
  cout << "Gender";
  gotoxy(90, 16);
  cout << "B_G";
  gotoxy(100, 16);
  cout << "Disease";
  gotoxy(130, 16);
  cout << "Reg - Date";

  int j = 18;
  for (int i = 0; i < patients_count; i++)
  {
    if (patient_name[i][0] == '\0')
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(70, j);
      cout << "patient's data deleted";
    }
    else
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(5, j);
      cout << patient_name[i];
      gotoxy(20, j);
      cout << patient_phone[i];
      gotoxy(40, j);
      cout << patient_mail[i];
      gotoxy(70, j);
      cout << patient_age[i];
      gotoxy(80, j);
      cout << patient_gender[i];
      gotoxy(90, j);
      cout << patient_blood[i];
      gotoxy(100, j);
      cout << patient_disease[i];
      gotoxy(130, j);
      cout << patient_reg_date[i];
    }
    j += 2;
  }

  string choice, serial;
  gotoxy(0, j);
  cout << "-----------MENU-----------";
  gotoxy(0, j + 1);
  cout << "1. Update Data         ";
  gotoxy(0, j + 2);
  cout << "2. Delete Data         ";
  gotoxy(0, j + 3);
  cout << "3. Exit                ";
  cout << endl
       << "Enter your choice:";
  cin >> choice;
  if (choice == "1")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be updated:";
    cin >> serial;
    update_patients(stoi(serial));
    view_patients();
  }
  else if (choice == "2")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be deleted:";
    cin >> serial;
    delete_patients(stoi(serial));
    view_patients();
  }
  else if (choice == "3")
  {
    cout << endl;
    system("pause");
    menu();
  }
  else
  {
    cout << endl
         << "Invalid choice" << endl;
    system("pause");
    view_patients();
  }
}
void view_donors()
{
  header();
  cout << "------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  cout << "                                                                      Registered donor                                                                                " << endl;
  cout << "------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  gotoxy(0, 16);
  cout << "Sr";
  gotoxy(5, 16);
  cout << "Name";
  gotoxy(20, 16);
  cout << "phone number";
  gotoxy(40, 16);
  cout << "Email";
  gotoxy(70, 16);
  cout << "Age";
  gotoxy(80, 16);
  cout << "Gender";
  gotoxy(90, 16);
  cout << "B_G";
  gotoxy(100, 16);
  cout << "Reg - Date";

  int j = 18;
  for (int i = 0; i < donors_count; i++)
  {
    if (donor_name[i][0] == '\0')
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(70, j);
      cout << " donor's data deleted";
    }
    else
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(5, j);
      cout << donor_name[i];
      gotoxy(20, j);
      cout << donor_phone[i];
      gotoxy(40, j);
      cout << donor_mail[i];
      gotoxy(70, j);
      cout << donor_age[i];
      gotoxy(80, j);
      cout << donor_gender[i];
      gotoxy(90, j);
      cout << donor_blood[i];
      gotoxy(100, j);
      cout << donor_reg_date[i];
    }
    j += 2;
  }
  string choice, serial;
  gotoxy(0, j);
  cout << "-----------MENU-----------";
  gotoxy(0, j + 1);
  cout << "1. Update Data         ";
  gotoxy(0, j + 2);
  cout << "2. Delete Data         ";
  gotoxy(0, j + 3);
  cout << "3. Exit                ";
  cout << endl
       << "Enter your choice:";
  cin >> choice;
  if (choice == "1")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be updated:";
    cin >> serial;
    update_donors(stoi(serial));
    view_donors();
  }
  else if (choice == "2")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be deleted:";
    cin >> serial;
    delete_donors(stoi(serial));
    view_donors();
  }
  else if (choice == "3")
  {
    cout << endl;
    system("pause");
    menu();
  }
  else
  {
    cout << endl
         << "Invalid choice" << endl;
    system("pause");
    view_donors();
  }
}

void view_managers()
{
  header();
  cout << "------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  cout << "                                                                   Registered manager                                                     " << endl;
  cout << "------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  gotoxy(0, 16);
  cout << "Sr";
  gotoxy(5, 16);
  cout << "Name";
  gotoxy(20, 16);
  cout << "phone number";
  gotoxy(40, 16);
  cout << "Email";
  gotoxy(65, 16);
  cout << "Username";
  gotoxy(85, 16);
  cout << "Gender";
  gotoxy(100, 16);
  cout << "Password";
  gotoxy(115, 16);
  cout << "Reg - Date";

  int j = 18;
  for (int i = 0; i < managers_count; i++)
  {
    if (manager_name[i][0] == '\0')
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(70, j);
      cout << " Manager's data deleted";
    }
    else
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(5, j);
      cout << manager_name[i];
      gotoxy(20, j);
      cout << manager_phone[i];
      gotoxy(40, j);
      cout << manager_mail[i];
      gotoxy(65, j);
      cout << manager_username[i];
      gotoxy(85, j);
      cout << manager_gender[i];
      gotoxy(100, j);
      cout << manager_password[i];
      gotoxy(115, j);
      cout << manager_reg_date[i];
    }
    j += 2;
  }
  string choice, serial;
  gotoxy(0, j);
  cout << "-----------MENU-----------";
  gotoxy(0, j + 1);
  cout << "1. Update Data         ";
  gotoxy(0, j + 2);
  cout << "2. Delete Data         ";
  gotoxy(0, j + 3);
  cout << "3. Exit                ";
  cout << endl
       << "Enter your choice:";
  cin >> choice;
  if (choice == "1")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be updated:";
    cin >> serial;
    update_managers(stoi(serial));
    view_managers();
  }
  else if (choice == "2")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be deleted:";
    cin >> serial;
    delete_managers(stoi(serial));
    view_managers();
  }
  else if (choice == "3")
  {
    cout << endl;
    system("pause");
    menu();
  }
  else
  {
    cout << endl
         << "Invalid choice" << endl;
    system("pause");
    view_managers();
  }
}

void view_staff()
{
  header();
  cout << "-----------------------------------------------------------------------------------------------------------------------------------------" << endl;
  cout << "                                                                   Registered staff                                                     " << endl;
  cout << "----------------------------------------------------------------------------------------------------------------------------------------" << endl;
  gotoxy(0, 16);
  cout << "Sr";
  gotoxy(5, 16);
  cout << "Name";
  gotoxy(20, 16);
  cout << "phone number";
  gotoxy(40, 16);
  cout << "Email";
  gotoxy(65, 16);
  cout << "Username";
  gotoxy(85, 16);
  cout << "Gender";
  gotoxy(100, 16);
  cout << "Password";
  gotoxy(115, 16);
  cout << "Reg - Date";

  int j = 18;
  for (int i = 0; i < staff_count; i++)
  {
    if (staff_name[i][0] == '\0')
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(70, j);
      cout << " staff's data deleted";
    }
    else
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(5, j);
      cout << staff_name[i];
      gotoxy(20, j);
      cout << staff_phone[i];
      gotoxy(40, j);
      cout << staff_mail[i];
      gotoxy(65, j);
      cout << staff_username[i];
      gotoxy(85, j);
      cout << staff_gender[i];
      gotoxy(100, j);
      cout << staff_password[i];
      gotoxy(115, j);
      cout << staff_reg_date[i];
    }
    j += 2;
  }
  string choice, serial;
  gotoxy(0, j);
  cout << "-----------MENU-----------";
  gotoxy(0, j + 1);
  cout << "1. Update Data         ";
  gotoxy(0, j + 2);
  cout << "2. Delete Data         ";
  gotoxy(0, j + 3);
  cout << "3. Exit                ";
  cout << endl
       << "Enter your choice:";
  cin >> choice;
  if (choice == "1")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be updated:";
    cin >> serial;
    update_staff(stoi(serial));
    view_staff();
  }
  else if (choice == "2")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be deleted:";
    cin >> serial;
    delete_staff(stoi(serial));
    view_staff();
  }
  else if (choice == "3")
  {
    cout << endl;
    system("pause");
    menu();
  }
  else
  {
    cout << endl
         << "Invalid choice" << endl;
    system("pause");
    view_staff();
  }
}

void view_doctors()
{
  header();
  cout << "-----------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  cout << "                                                                   Registered doctor                                                                       " << endl;
  cout << "-----------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  gotoxy(0, 16);
  cout << "Sr";
  gotoxy(5, 16);
  cout << "Name";
  gotoxy(20, 16);
  cout << "phone number";
  gotoxy(40, 16);
  cout << "Email";
  gotoxy(65, 16);
  cout << "Username";
  gotoxy(80, 16);
  cout << "Gender";
  gotoxy(90, 16);
  cout << "Password";
  gotoxy(105, 16);
  cout << "Reg - Date";
  gotoxy(125, 16);
  cout << "age";
  gotoxy(135, 16);
  cout << "Speciality";

  int j = 18;
  for (int i = 0; i < doctors_count; i++)
  {
    if (doctor_name[i][0] == '\0')
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(70, j);
      cout << " doctor's data deleted";
    }
    else
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(5, j);
      cout << doctor_name[i];
      gotoxy(20, j);
      cout << doctor_phone[i];
      gotoxy(40, j);
      cout << doctor_mail[i];
      gotoxy(65, j);
      cout << doctor_username[i];
      gotoxy(80, j);
      cout << doctor_gender[i];
      gotoxy(90, j);
      cout << doctor_password[i];
      gotoxy(105, j);
      cout << doctor_reg_date[i];
      gotoxy(125, j);
      cout << doctor_age[i];
      gotoxy(135, j);
      cout << doctor_speciality[i];
    }
    j += 2;
  }

  string choice, serial;
  gotoxy(0, j);
  cout << "-----------MENU-----------";
  gotoxy(0, j + 1);
  cout << "1. Update Data         ";
  gotoxy(0, j + 2);
  cout << "2. Delete Data         ";
  gotoxy(0, j + 3);
  cout << "3. Exit                ";
  cout << endl
       << "Enter your choice:";
  cin >> choice;
  if (choice == "1")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be updated:";
    cin >> serial;
    update_doctors(stoi(serial));
    view_doctors();
  }
  else if (choice == "2")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be deleted:";
    cin >> serial;
    delete_doctors(stoi(serial));
    view_doctors();
  }
  else if (choice == "3")
  {
    cout << endl;
    system("pause");
    menu();
  }
  else
  {
    cout << endl
         << "Invalid choice" << endl;
    system("pause");
    view_doctors();
  }
}

void view_admins()
{
  header();
  cout << "---------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  cout << "                                                                         Registered admin                                                                      " << endl;
  cout << "---------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  gotoxy(0, 16);
  cout << "Sr";
  gotoxy(5, 16);
  cout << "Name";
  gotoxy(20, 16);
  cout << "Username";
  gotoxy(35, 16);
  cout << "Password";
  gotoxy(55, 16);
  cout << "Reg - Date";
  loadData();
  int j = 18;
  for (int i = 0; i < admins_count; i++)
  {
    gotoxy(0, j);
    cout << i + 1;
    gotoxy(5, j);
    cout << admin[i][0];
    gotoxy(20, j);
    cout << admin[i][1];
    gotoxy(35, j);
    cout << admin[i][2];
    gotoxy(55, j);
    cout << admin[i][3];
    j += 2;
  }
  string choice, serial;
  gotoxy(0, j);
  cout << "-----------MENU-----------";
  gotoxy(0, j + 1);
  cout << "1. Update Data         ";
  gotoxy(0, j + 2);
  cout << "2. Delete Data         ";
  gotoxy(0, j + 3);
  cout << "3. Exit                ";
  cout << endl
       << "Enter your choice:";
  cin >> choice;
  if (choice == "1")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be updated:";
    cin >> serial;
    update_admin(stoi(serial));
    view_admins();
  }
  else if (choice == "2")
  {
    gotoxy(0, j + 5);
    cout << "Enter the SR# of data to be deleted:";
    cin >> serial;
    delete_admin(stoi(serial));
    view_admins();
  }
  else if (choice == "3")
  {
    cout << endl;
    system("pause");
    menu();
  }
  else
  {
    cout << endl
         << "Invalid choice" << endl;
    system("pause");
    view_doctors();
  }
}

void retrive_donors()
{
  header();
  cout << "------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  cout << "                                                                      Registered donor                                                                                " << endl;
  cout << "------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
  gotoxy(0, 16);
  cout << "Sr";
  gotoxy(5, 16);
  cout << "Name";
  gotoxy(20, 16);
  cout << "phone number";
  gotoxy(40, 16);
  cout << "Email";
  gotoxy(70, 16);
  cout << "Age";
  gotoxy(80, 16);
  cout << "Gender";
  gotoxy(90, 16);
  cout << "B_G";
  gotoxy(100, 16);
  cout << "Reg - Date";

  int j = 18;
  for (int i = 0; i < donors_count; i++)
  {
    if (donor_name[i][0] == '\0')
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(70, j);
      cout << " donor's data deleted";
    }
    else
    {
      gotoxy(0, j);
      cout << i + 1;
      gotoxy(5, j);
      cout << donor_name[i];
      gotoxy(20, j);
      cout << donor_phone[i];
      gotoxy(40, j);
      cout << donor_mail[i];
      gotoxy(70, j);
      cout << donor_age[i];
      gotoxy(80, j);
      cout << donor_gender[i];
      gotoxy(90, j);
      cout << donor_blood[i];
      gotoxy(100, j);
      cout << donor_reg_date[i];
    }
    j += 2;
  }

  cout << endl<<endl;

  system("pause");
}

void delete_patients(int serial)
{
  int idx = serial - 1;
  patient_name[idx] = '\0';
  patient_phone[idx] = '\0';
  patient_age[idx] = '\0';
  patient_gender[idx] = '\0';
  patient_mail[idx] = '\0';
  patient_blood[idx] = '\0';
  patient_disease[idx] = '\0';
  patient_reg_date[idx] = '\0';

  for (int i = idx; i < patients_count; i++)
  {
    patient_name[i] = patient_name[i + 1];
    patient_phone[i] = patient_phone[i + 1];
    patient_age[i] = patient_age[i + 1];
    patient_gender[i] = patient_gender[i + 1];
    patient_mail[i] = patient_mail[i + 1];
    patient_blood[i] = patient_blood[i + 1];
    patient_disease[i] = patient_disease[i + 1];
    patient_reg_date[i] = patient_reg_date[i + 1];
  }
  patients_count--;
}
void delete_donors(int seriel)
{
  int idx = seriel - 1;
  donor_name[idx] = '\0';
  donor_phone[idx] = '\0';
  donor_age[idx] = '\0';
  donor_gender[idx] = '\0';
  donor_mail[idx] = '\0';
  donor_blood[idx] = '\0',
  donor_reg_date[idx] = '\0';

  for (int i = idx; i < donors_count; i++)
  {
    donor_name[i] = donor_name[i + 1];
    donor_phone[i] = donor_phone[i + 1];
    donor_age[i] = donor_age[i + 1];
    donor_gender[i] = donor_gender[i + 1];
    donor_mail[i] = donor_mail[i + 1];
    donor_blood[i] = donor_blood[i + 1];
    donor_reg_date[i] = donor_reg_date[i + 1];
  }
  donors_count--;
}
void delete_managers(int seriel)
{
  int idx = seriel - 1;
  manager_name[idx] = '\0';
  manager_username[idx] = '\0';
  manager_password[idx] = '\0';
  manager_gender[idx] = '\0';
  manager_mail[idx] = '\0';
  manager_phone[idx] = '\0';
  manager_reg_date[idx] = '\0';

  for (int i = idx; i < managers_count; i++)
  {
    manager_name[i] = manager_name[i + 1];
    manager_username[i] = manager_username[i + 1];
    manager_password[i] = manager_password[i + 1];
    manager_gender[i] = manager_gender[i + 1];
    manager_mail[i] = manager_mail[i + 1];
    manager_phone[i] = manager_phone[i + 1];
    manager_reg_date[i] = manager_reg_date[i + 1];
  }
  managers_count--;
}
void delete_staff(int seriel)
{
  int idx = seriel - 1;
  staff_name[idx] = '\0';
  staff_username[idx] = '\0';
  staff_password[idx] = '\0';
  staff_gender[idx] = '\0';
  staff_mail[idx] = '\0';
  staff_phone[idx] = '\0';
  staff_reg_date[idx] = '\0';

  for (int i = idx; i < staff_count; i++)
  {
    staff_name[i] = staff_name[i + 1];
    staff_username[i] = staff_username[i + 1];
    staff_password[i] = staff_password[i + 1];
    staff_gender[i] = staff_gender[i + 1];
    staff_mail[i] = staff_mail[i + 1];
    staff_phone[i] = staff_phone[i + 1];
    staff_reg_date[i] = staff_reg_date[i + 1];
  }
  staff_count--;
}
void delete_doctors(int seriel)
{
  int idx = seriel - 1;
  doctor_name[idx] = '\0';
  doctor_username[idx] = '\0';
  doctor_password[idx] = '\0';
  doctor_gender[idx] = '\0';
  doctor_mail[idx] = '\0';
  doctor_phone[idx] = '\0';
  doctor_reg_date[idx] = '\0';
  doctor_age[idx] = '\0';
  doctor_speciality[idx] = '\0';

  for (int i = idx; i < doctors_count; i++)
  {
    doctor_name[i] = doctor_name[i + 1];
    doctor_username[i] = doctor_username[i + 1];
    doctor_password[i] = doctor_password[i + 1];
    doctor_gender[i] = doctor_gender[i + 1];
    doctor_mail[i] = doctor_mail[i + 1];
    doctor_phone[i] = doctor_phone[i + 1];
    doctor_reg_date[i] = doctor_reg_date[i + 1];
    doctor_age[i] = doctor_age[i + 1];
    doctor_speciality[i] = doctor_speciality[i + 1];
  }
  doctors_count--;
}
void delete_admin(int seriel)
{
  int idx = seriel - 1;
  admin[idx][0] = '\0';
  admin[idx][1] = '\0';
  admin[idx][2] = '\0';
  admin[idx][3] = '\0';

  for (int i = idx; i < admins_count; i++)
  {
    admin[i][0] = admin[i + 1][0];
    admin[i][1] = admin[i + 1][1];
    admin[i][2] = admin[i + 1][2];
    admin[i][3] = admin[i + 1][3];
  }
  admins_count--;

  storeData();
}
void update_patients(int seriel)
{
  system("cls");
  header();
  cout << "----------------- update patient's data ----------------" << endl;
  int idx = seriel - 1;
  string name, phone, age, gender, mail, blood, disease;
  gotoxy(0, 14);
  cout << " previous data :                     " << patient_name[idx];
  gotoxy(0, 16);
  cout << " New      data :                     ";
  cin.ignore();
  getline(cin, name);

  while (!isNameValidate(name))
  {
    gotoxy(37, 16);
    cout << "                                     ";
    gotoxy(37, 16);
    getline(cin, name);
  }
  gotoxy(0, 18);
  cout << " previous data :                     " << patient_phone[idx];
  gotoxy(0, 20);
  cout << " New      data :                     ";
  getline(cin, phone);
  while (!isPhoneNumberValidate(phone))
  {
    gotoxy(37, 20);
    cout << "                                     ";
    gotoxy(37, 20);
    getline(cin, phone);
  }
  gotoxy(0, 22);
  cout << " previous data :                     " << patient_age[idx];
  gotoxy(0, 24);
  cout << " New      data :                     ";
  getline(cin, age);
  while (!isPatientAgeValidate(age))
  {
    gotoxy(37, 24);
    cout << "                                      ";
    gotoxy(37, 24);
    getline(cin, age);
  }
  gotoxy(0, 26);
  cout << " previous data :                     " << patient_gender[idx];
  gotoxy(0, 28);
  cout << " New      data :                     ";
  getline(cin, gender);
  while (!ischeckgender(gender))
  {
    gotoxy(37, 28);
    cout << "                                     ";
    gotoxy(37, 28);
    getline(cin, gender);
  }
  gotoxy(0, 30);
  cout << " previous data :                     " << patient_mail[idx];
  gotoxy(0, 32);
  cout << " New      data :                     ";
  getline(cin, mail);
  while (!isEmailValidate(mail))
  {
    gotoxy(37, 32);
    cout << "                                     ";
    gotoxy(37, 32);
    getline(cin, mail);
  }
  gotoxy(0, 34);
  cout << " previous data :                     " << patient_blood[idx];
  gotoxy(0, 36);
  cout << " New      data :                     ";
  getline(cin, blood);
  while (!checkbloodgroup(blood))
  {
    gotoxy(37, 36);
    cout << "                                     ";
    gotoxy(37, 36);
    getline(cin, blood);
  }
  gotoxy(0, 38);
  cout << " previous data :                     " << patient_disease[idx];
  gotoxy(0, 40);
  cout << " New      data :                     ";
  getline(cin, disease);
  while (!isDisAndSpecValidate(disease))
  {
    gotoxy(37, 40);
    cout << "                                      ";
    gotoxy(37, 40);
    getline(cin, disease);
  }

  patient_name[idx] = name;
  patient_phone[idx] = phone;
  patient_age[idx] = age;
  patient_gender[idx] = gender;
  patient_mail[idx] = mail;
  patient_blood[idx] = blood;
  patient_disease[idx] = disease;
}
void update_donors(int seriel)
{
  system("cls");
  header();
  cout << "----------------- update donor's data ----------------" << endl;

  int idx = seriel - 1;
  string name, phone, age, gender, mail, blood;
  gotoxy(0, 14);
  cout << " previous data :                     " << donor_name[idx];
  gotoxy(0, 16);
  cout << " New      data :                     ";
  cin.ignore();
  getline(cin, name);

  while (!isNameValidate(name))
  {
    gotoxy(37, 16);
    cout << "                                     ";
    gotoxy(37, 16);
    getline(cin, name);
  }
  gotoxy(0, 18);
  cout << " previous data :                     " << donor_phone[idx];
  gotoxy(0, 20);
  cout << " New      data :                     ";
  getline(cin, phone);
  while (!isPhoneNumberValidate(phone))
  {
    gotoxy(37, 20);
    cout << "                                     ";
    gotoxy(37, 20);
    getline(cin, phone);
  }
  gotoxy(0, 22);
  cout << " previous data :                     " << donor_age[idx];
  gotoxy(0, 24);
  cout << " New      data :                     ";
  getline(cin, age);
  while (!isAgeValidate(age))
  {
    gotoxy(37, 24);
    cout << "                                     ";
    gotoxy(37, 24);
    getline(cin, age);
  }
  gotoxy(0, 26);
  cout << " previous data :                     " << donor_gender[idx];
  gotoxy(0, 28);
  cout << " New      data :                     ";
  getline(cin, gender);
  while (!ischeckgender(gender))
  {
    gotoxy(37, 28);
    cout << "                                     ";
    gotoxy(37, 28);
    getline(cin, gender);
  }
  gotoxy(0, 30);
  cout << " previous data :                     " << donor_mail[idx];
  gotoxy(0, 32);
  cout << " New      data :                     ";
  getline(cin, mail);
  while (!isEmailValidate(mail))
  {
    gotoxy(37, 32);
    cout << "                                      ";
    gotoxy(37, 32);
    getline(cin, mail);
  }
  gotoxy(0, 34);
  cout << " previous data :                     " << donor_blood[idx];
  gotoxy(0, 36);
  cout << " New      data :                     ";
  getline(cin, blood);
  while (!checkbloodgroup(blood))
  {
    gotoxy(37, 36);
    cout << "                                     ";
    gotoxy(37, 36);
    getline(cin, blood);
  }

  donor_name[idx] = name;
  donor_phone[idx] = phone;
  donor_age[idx] = age;
  donor_gender[idx] = gender;
  donor_mail[idx] = mail;
  donor_blood[idx] = blood;
}
void update_managers(int seriel)
{
  system("cls");
  header();
  cout << "----------------- update manager's data ----------------" << endl;
  int idx = seriel - 1;
  string name, phone, gender, mail;
  gotoxy(0, 14);
  cout << " previous data :                     " << manager_name[idx];
  gotoxy(0, 16);
  cout << " New      data :                     ";
  cin.ignore();
  getline(cin, name);

  while (!isNameValidate(name))
  {
    gotoxy(37, 16);
    cout << "                                    ";
    gotoxy(37, 16);
    getline(cin, name);
  }
  gotoxy(0, 18);
  cout << " previous data :                     " << manager_phone[idx];
  gotoxy(0, 20);
  cout << " New      data :                     ";
  getline(cin, phone);
  while (!isPhoneNumberValidate(phone))
  {
    gotoxy(37, 20);
    cout << "                                     ";
    gotoxy(37, 20);
    getline(cin, phone);
  }
  gotoxy(0, 22);
  cout << " previous data :                     " << manager_gender[idx];
  gotoxy(0, 24);
  cout << " New      data :                     ";
  getline(cin, gender);
  while (!ischeckgender(gender))
  {
    gotoxy(37, 24);
    cout << "                                     ";
    gotoxy(37, 24);
    getline(cin, gender);
  }
  gotoxy(0, 26);
  cout << " previous data :                     " << manager_mail[idx];
  gotoxy(0, 28);
  cout << " New      data :                     ";
  getline(cin, mail);
  while (!isEmailValidate(mail))
  {
    gotoxy(37, 28);
    cout << "                                     ";
    gotoxy(37, 28);
    getline(cin, mail);
  }

  donor_name[idx] = name;
  donor_phone[idx] = phone;
  donor_gender[idx] = gender;
  donor_mail[idx] = mail;
}
void update_staff(int seriel)
{
  system("cls");
  header();
  cout << "----------------- update staff data ----------------" << endl;
  int idx = seriel - 1;
  string name, phone, gender, mail;
  gotoxy(0, 14);
  cout << " previous data :                     " << staff_name[idx];
  gotoxy(0, 16);
  cout << " New      data :                     ";
  cin.ignore();
  getline(cin, name);

  while (!isNameValidate(name))
  {
    gotoxy(37, 16);
    cout << "                                     ";
    gotoxy(37, 16);
    getline(cin, name);
  }
  gotoxy(0, 18);
  cout << " previous data :                     " << staff_phone[idx];
  gotoxy(0, 20);
  cout << " New      data :                     ";
  getline(cin, phone);
  while (!isPhoneNumberValidate(phone))
  {
    gotoxy(37, 20);
    cout << "                                     ";
    gotoxy(37, 20);
    getline(cin, phone);
  }
  gotoxy(0, 22);
  cout << " previous data :                     " << staff_gender[idx];
  gotoxy(0, 24);
  cout << " New      data :                     ";
  getline(cin, gender);
  while (!ischeckgender(gender))
  {
    gotoxy(37, 24);
    cout << "                                     ";
    gotoxy(37, 24);
    getline(cin, gender);
  }
  gotoxy(0, 26);
  cout << " previous data :                     " << staff_mail[idx];
  gotoxy(0, 28);
  cout << " New      data :                     ";
  getline(cin, mail);
  while (!isEmailValidate(mail))
  {
    gotoxy(37, 28);
    cout << "                                     ";
    gotoxy(37, 28);
    getline(cin, mail);
  }

  staff_name[idx] = name;
  staff_phone[idx] = phone;
  staff_gender[idx] = gender;
  staff_mail[idx] = mail;
}
void update_admin(int seriel)
{
  system("cls");
  header();
  cout << "----------------- update admin data ----------------" << endl;
  int idx = seriel - 1;
  string name, username, password;
  gotoxy(0, 14);
  cout << " previous data :                     " << admin[idx][0];
  gotoxy(0, 16);
  cout << " New      data :                     ";
  cin.ignore();
  getline(cin, name);

  while (!isNameValidate(name))
  {
    gotoxy(37, 16);
    cout << "                                     ";
    gotoxy(37, 16);
    getline(cin, name);
  }
  gotoxy(0, 18);
  cout << " previous data :                     " << admin[idx][1];
  gotoxy(0, 20);
  cout << " New      data :                     ";
  getline(cin, username);
  while (!isUsernameValidate(username))
  {
    gotoxy(37, 20);
    cout << "                                     ";
    gotoxy(37, 20);
    getline(cin, username);
  }
  gotoxy(0, 22);
  cout << " previous data :                     " << admin[idx][2];
  gotoxy(0, 24);
  cout << " New      data :                     ";
  getline(cin, password);
  while (!isPasswordValidate(password))
  {
    gotoxy(37, 24);
    cout << "                                     ";
    gotoxy(37, 24);
    getline(cin, password);
  }

  admin[idx][0] = name;
  admin[idx][1] = username;
  admin[idx][2] = password;

  storeData();
}
void update_doctors(int seriel)
{
  system("cls");
  header();
  cout << "----------------- update donor's data ----------------" << endl;
  int idx = seriel - 1;
  string name, phone, gender, mail, age;
  gotoxy(0, 14);
  cout << " previous data :                     " << doctor_name[idx];
  gotoxy(0, 16);
  cout << " New      data :                     ";
  cin.ignore();
  getline(cin, name);

  while (!isNameValidate(name))
  {
    gotoxy(37, 16);
    cout << "                                      ";
    gotoxy(37, 16);
    getline(cin, name);
  }
  gotoxy(0, 18);
  cout << " previous data :                     " << doctor_phone[idx];
  gotoxy(0, 20);
  cout << " New      data :                     ";
  getline(cin, phone);
  while (!isPhoneNumberValidate(phone))
  {
    gotoxy(37, 20);
    cout << "                                     ";
    gotoxy(37, 20);
    getline(cin, phone);
  }
  gotoxy(0, 22);
  cout << " previous data :                     " << doctor_gender[idx];
  gotoxy(0, 24);
  cout << " New      data :                     ";
  getline(cin, gender);
  while (!ischeckgender(gender))
  {
    gotoxy(37, 24);
    cout << "                                    ";
    gotoxy(37, 24);
    getline(cin, gender);
  }
  gotoxy(0, 26);
  cout << " previous data :                     " << doctor_mail[idx];
  gotoxy(0, 28);
  cout << " New      data :                     ";
  getline(cin, mail);
  while (!isEmailValidate(mail))
  {
    gotoxy(37, 28);
    cout << "                                         ";
    gotoxy(37, 28);
    getline(cin, mail);
  }
  gotoxy(0, 30);
  cout << " previous data :                     " << doctor_age[idx];
  gotoxy(0, 32);
  cout << " New      data :                     ";
  getline(cin, age);
  while (!isAgeValidate(age))
  {
    gotoxy(37, 32);
    cout << "                                         ";
    gotoxy(37, 32);
    getline(cin, age);
  }
  doctor_name[idx] = name;
  doctor_phone[idx] = phone;
  doctor_gender[idx] = gender;
  doctor_mail[idx] = mail;
  doctor_age[idx] = age;
}
void loadData()
{
  fstream fname, fusername, fpassword, fdate;
  fname.open("name.txt", ios::in);
  fusername.open("username.txt", ios::in);
  fpassword.open("password.txt", ios::in);
  fdate.open("date.txt", ios::in);
  string name, username, password, date;
  int idx = 0;
  while (!fname.eof())
  {
    getline(fname, name);
    getline(fusername, username);
    getline(fpassword, password);
    getline(fdate, date);
    admin[idx][0] = name;
    admin[idx][1] = username;
    admin[idx][2] = password;
    admin[idx][3] = date;
    idx++;
  }
  fname.close();
  fusername.close();
  fdate.close();
  fdate.close();
}
void storeData()
{
  fstream fname, fusername, fpassword, fdate;
  fname.open("name.txt", ios::out);
  fusername.open("username.txt", ios::out);
  fpassword.open("password.txt", ios::out);
  fdate.open("date.txt", ios::out);

  for (int i = 0; i < admins_count; i++)
  {
    fname << admin[i][0] << endl;
    fusername << admin[i][1] << endl;
    fpassword << admin[i][2] << endl;
    fdate << admin[i][3] << endl;
  }
  fname.close();
  fusername.close();
  fpassword.close();
  fdate.close();
}
bool isEmailValidate(string email)
{
  bool atsign = false, dotsign = false, space = false;
  int i = 0;
  while (email[i] != '\0')
  {
    if (email[i] == '@')
      atsign = true;
    if (email[i] == '.')
      dotsign = true;
    if (email[i] == ' ')
      space = true;
    i++;
  }

  if (i <= 50 && i >= 15 && dotsign && !space && atsign)
    return true;

  return false;
}
bool isAgeValidate(string age)
{

  if (age == "18" || age == "19" || age == "20" || age == "21" || age == "22" || age == "23" ||
      age == "24" || age == "25" || age == "26" || age == "27" || age == "28" || age == "29" || age == "30")
    return true;
  else
    return false;
}
bool ischeckgender(string gender)
{
  if (gender == "M" || gender == "m" || gender == "F" || gender == "f")
    return true;
  else
    return false;
}
bool checkbloodgroup(string blood_Group)
{
  if (blood_Group == "AB+" || blood_Group == "AB-" || blood_Group == "A-" || blood_Group == "A+" ||
      blood_Group == "O+" || blood_Group == "O-" || blood_Group == "B+" || blood_Group == "B-")
    return true;
  else
    return false;
}
bool isNameValidate(string name)
{
  bool isSpace = false, capital_alphabat = false, small_alphabat = false;
  int idx = 0;
  while (name[idx] != '\0')
  {

    if (name[idx] >= 65 || name[idx] <= 90)
      capital_alphabat = true;
    if (name[idx] >= 97 || name[idx] <= 122)
      small_alphabat = true;
    if (name[idx] == ' ')
      isSpace = true;
    idx++;
  }
  if ((idx > 5 && idx < 30) && (small_alphabat || capital_alphabat) && (isSpace))
    return true;
  else
    return false;
}
bool isPhoneNumberValidate(string Phone_Number)
{
  bool is_Number = true;
  int idx = 0;
  while (Phone_Number[idx] != '\0')
  {
    if (!(Phone_Number[idx] >= 48 && Phone_Number[idx] <= 57))
      is_Number = false;
    idx++;
  }
  if (idx == 11 && is_Number)
    return true;
  else
    return false;
}
bool isUsernameValidate(string Username)
{
  bool isSpace = false, isNumber = false, isSmallAlphabat = false, isdot = false, isDash = false;
  int idx = 0;
  while (Username[idx] != '\0')
  {
    if (Username[idx] >= 48 && Username[idx] <= 57)
      isNumber = true;
    if (Username[idx] == ' ')
      isSpace = true;
    if (Username[idx] >= 97 && Username[idx] <= 112)
      isSmallAlphabat = true;
    if (Username[idx] == '.')
      isdot = false;
    if (Username[idx] == '-')
      isDash = false;
    idx++;
  }
  if ((idx >= 5 && idx <= 10 && !isSpace) && (!isSpace) && (isDash || isSmallAlphabat || isdot))
    return true;
  else
    return false;
}
bool isPasswordValidate(string password)
{
  bool isSpace = false;
  int idx = 0;
  while (password[idx] != '\0')
  {
    if (password[idx] == ' ')
      isSpace = true;
    idx++;
  }
  if (idx >= 8 && !isSpace)
    return true;
  else
    return false;
}
bool isPatientAgeValidate(string age)
{
  bool isNumber = true, isSpace = false;
  int idx = 0;
  while (age[idx] != '\0')
  {
    if (!(age[idx] >= 48 && age[idx] <= 57))
      isNumber = false;
    if (age[idx] == ' ')
      isSpace = true;
    idx++;
  }
  if ((idx >= 1 && idx <= 2) && (!isSpace) && isNumber)
    return true;
  else
    return false;
}
bool isDisAndSpecValidate(string Speciality)
{
  bool isSmallAlphabat = false, isCapitalAlphabat = false;
  int idx = 0;
  while (Speciality[idx] != '\0')
  {
    if (Speciality[idx] >= 65 && Speciality[idx] <= 90)
      isCapitalAlphabat = true;
    if (Speciality[idx] >= 97 && Speciality[idx] <= 122)
      isSmallAlphabat = true;
    idx++;
  }
  if ((isCapitalAlphabat && isSmallAlphabat))
    return true;
  else
    return false;
}
bool isValidDate(string date)
{
  int length = date.length();

  for (int i = 0; i < length; i++)
  {
    if (!((date[i] >= 48 && date[i] <= 57) || (date[i] == '-')))
      return false;
  }

  if (length != 10 || date[2] != '-' || date[5] != '-')
  {
    return false;
  }

  string temp;
  int day, month, year, idx = 0;
  while (idx < 2)
  {
    temp += date[idx];
    idx++;
  }
  day = stoi(temp);
  temp = "";
  idx = 3;

  while (idx < 5)
  {
    temp += date[idx];
    idx++;
  }
  month = stoi(temp);
  temp = "";
  idx = 6;

  while (idx < length)
  {
    temp += date[idx];
    idx++;
  }
  year = stoi(temp);

  if (month < 1 || month > 12)
  {
    return false;
  }

  int daysInMonth = 31;
  if (month == 4 || month == 6 || month == 9 || month == 11)
  {
    daysInMonth = 30;
  }
  else if (month == 2)
  {
    if (year % 4 == 0)
      daysInMonth = 29;
    else
      daysInMonth = 28;
  }

  if (day < 1 || day > daysInMonth)
  {
    return false;
  }

  if (year < 2000 || year > 2024)
  {
    return false;
  }

  return true;
}
void gotoxy(int x, int y)
{
  COORD coordinates;
  coordinates.X = x;
  coordinates.Y = y;
  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinates);
}