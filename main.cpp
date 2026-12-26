#include<iostream>
#include<string>
#include <fstream>
#include <limits>
using namespace std;
struct book
{
    string Title;
    string Author;
    bool available;
};
//======================global Variables====================
book library[50];
int total_books = 0;
const string Admin_Username = "admin";
const string Admin_password = "admin";
// ================= Default Books ===========================
void loadDefaultBooks() {
    library[0] = { "C++ Basics", "Bjarne Stroustrup", true };
    library[1] = { "Data Structures", "Mark Allen", true };
    library[2] = { "Algorithms", "Thomas Cormen", true };
    total_books = 3;
}
// ====================== load books from books file into the memory========================
void load_book()
{
    total_books = 0;
    ifstream file("books.txt");
    if (!file.is_open())
    {
        return;
    }
    cout << "Loading books...\n";

    while (total_books < 50 &&
        getline(file, library[total_books].Title, ',') &&
        getline(file, library[total_books].Author, ',') &&
        (file >> library[total_books].available))
    {

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        total_books++;
    }
    file.close();
}
//====================save the changes in books file from the library arrey=============
void save_books()
{
    ofstream file("books.txt");

    if (!file.is_open())
    {
        cout << "Error: Could not save data to file.\n";
        return;
    }

    for (short i = 0; i < total_books; i++)
    {

        file << library[i].Title << "," << library[i].Author << ","
            << library[i].available << endl;
    }
    file.close();
}

//====================show the books in the library==========================
void bookslist()
{
    cout << "\n-------------LIBRARY BOOKS--------------\n";
    if (total_books == 0)
    {
        cout << "The Library Is Empty \n";
        return;
    }


    else {
        for (short i = 0; i < total_books; i++)
        {


            cout << " book Title :" << (i + 1) << "\t " << ":" << library[i].Title << "\n";
            cout << " Author :" << library[i].Author << "\n";
            cout << " Available :" << (library[i].available ? "Available" : "Borrowed") << "\n";
            cout << "\n---------------------------------------------\n";
        }
    }
}
//===================delete books from library=========
void deletebook()
{


    short usr_choice;
    cout << "----------------- Delete Book---------------\n";
    bookslist();
    cout << "Enter The Number of the book you want to delete  \n";

    
    while (!(cin >> usr_choice)) {
        cout << "Error: Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    usr_choice--;
    if (usr_choice >= 0 && usr_choice < total_books)
    {
        for (short i = usr_choice; i < total_books - 1; i++)
        {
            library[i] = library[i + 1];


        }

        total_books--;
        cout << "The Book Has Deleted  successfully \n";
        save_books();
    }
    cout << "-----------------------------------------------\n";
}
//==================add books=======================
void addbook()
{
    if (total_books >= 50)
    {
        cout << "No Enough Space In Library \n";
        return;
    }
    else
    {
        short choice;
        
        do
        {
            
            cout << "--------ADD A NEW BOOK-------------\n";
            cout << "============================\n";
            cout << "enter a book title \n";
            string temptitle, tempauthor;
            bool vaildtitle = false;
            bool vaildauthor = false;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            getline(cin,temptitle);
            cout << "Enter a book Author \n";
            getline(cin,tempauthor);
            for (int i = 0; i < temptitle.length(); i++)
            {
                char current_charcter=temptitle[i];
                if ((current_charcter >= 'a' && 'z') || (current_charcter >= 'A' && 'Z') || (current_charcter >= '0' && '9'))
                {
                    vaildtitle = true;
                    break;
                }
               
            }
            for (int i = 0; i < tempauthor.length(); i++)
            {
                char current_charcter = tempauthor[i];
                if ((current_charcter >= 'a' && current_charcter<='z') || (current_charcter >= 'A' && current_charcter <= 'Z') || (current_charcter >= '0' && current_charcter <= '9'))
                {
                    vaildauthor = true;
                    break;
                }

            }
            if (vaildtitle == true && vaildauthor == true)
            {
                library[total_books].Title = temptitle; 
                    library[total_books].Author = tempauthor; 
                    library[total_books].available = true; 
                
                   cout << "The Book Has Added Succsfuly \n";
                   ofstream file("books.txt", ios::app);
                   file << library[total_books].Title << "," << library[total_books].Author << "," << library[total_books].available << endl;
                   file.close();
                   total_books++;
            }
            else

            {
                cout << "Error:Please Enter a Valied Data \n";
              
            }

        
       
            cout << "Add a New Book ? \n";
            cout << "1: Yes \n";
            cout << "2: No \n";

                while (!(cin >> choice)) {
                    cout << "Error: Please enter a valid number (1 or 2): ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

           
     

        } while (choice != 2);

    }
}
// ================= create student account =================
void makeaccount()
{

    string username, password, pass;
    cout << "======== Register Now ==========\n";
    cout << "Enter a Your Name \n";
    cin >> username;
    cout << "Enter a Password \n";
    cin >> password;
    do
    {
        cout << "Rewrite your Password \n";
        cin >> pass;
    } while (pass != password);
    ofstream file("users.txt", ios::app);
    file << username << "\t" << password << endl;
    cout << "The Account successfly created \n";

}
// ================= log in the account from the users file data=============
bool login()
{
    string username, password;
    string savedname, savedpassword;
    cout << "==========log In ============ \n";
    cout << "Enter The UserName \n ";
    cin >> username;
    cout << "Enter The Password \n";
    cin >> password;
    ifstream file("users.txt");
    while (file >> savedname >> savedpassword)
    {
        if (username == savedname && password == savedpassword)
        {
            file.close();
            cout << "You have successfully logged in \n";
            return true;
        }


    }

    cout << "The Login Was Failed \n";
    file.close();
    return false;
}
// ================return books to library ===============
void returnbook()
{
    short usr_choice;
    bookslist();
    cout << "Choose The book Number You Want to Return  \n ";

    
    while (!(cin >> usr_choice)) {
        cout << "Error: Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    usr_choice--;
    if (usr_choice >= 0 && usr_choice < total_books)
    {
        if (library[usr_choice].available == false)
        {
            cout << "You Have Returned The Book Thank You \n";
            library[usr_choice].available = true;
            save_books();
        }
        else
            cout << "You're Don't  own This book \n";
    }
    else
        cout << "Please Enter a Valied Number \n ";
}
// =============== borreow book from library ==============
void borrowbook()
{


    short usr_choice;
    cout << "------------- borrow a book   -------------\n";
    bookslist();
    cout << "choose a book \n";

    
    while (!(cin >> usr_choice)) {
        cout << "Error: Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    usr_choice--;
    if (usr_choice >= 0 && usr_choice < total_books)
    {
        if (library[usr_choice].available == 1)
        {
            cout << "You Are Have borrwed The book successfully \n";
            library[usr_choice].available = false;
            save_books();

        }
        else
            cout << "The Book Is Not Avilable \n";


    }
    else
        cout << "Please Enter a Vaild Value \n";
}
// ================= Admin Menu  ==========================
void Admin_interface()
{
    short choice;
    do
    {
        cout << "-----------------------------Admin Menu ----------------------------\n";
        cout << "welcome To library Mangement System \n";
        cout << "---------------------------------------------------------------------\n";
        cout << "Options : \n";
        cout << " 1: Add Book \n ";
        cout << "2: Delete Book \n ";
        cout << "3: Show Available Books \n";
        cout << " 4: logout  \n";
        cout << "Choose One Option \n";

        
        while (!(cin >> choice)) {
            cout << "Error: Please enter a valid number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice)
        {
        case 1:
        {
            addbook();
            break;
        }
        case 2:
        {
            deletebook();
            break;
        }
        case 3:
        {
            bookslist();
            break;
        }

        default:
            if (choice != 4) cout << "Please Enter a Valid Number \n";
        }

    } while (choice != 4);

}
// ================= Student Menu ===================
void student_interface()
{
    short choice;
    cout << "----------------- Welcome -------------------\n";
    cout << "1: create Account \n";
    cout << "2: LOG IN \n";
    cout << "Enter Your Choice \n";

    
    while (!(cin >> choice)) {
        cout << "Error: Please enter a valid number (1 or 2): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (choice == 1)
    {
        makeaccount();


    }
    else if (choice == 2)
    {
        if (login() == true)
        {
            short usr_choice;

            while (true)
            {

                cout << "------------------ Libraray-------------------\n";
                cout << "choose an  option \n";
                cout << "1: show Books \n";
                cout << "2: Borrowbook \n";
                cout << "3: Return Book \n";
                cout << "4: Logout \n ";
                cout << "Choose  a Option \n";

                
                while (!(cin >> usr_choice)) {
                    cout << "Error: Please enter a valid number: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                switch (usr_choice)
                {
                case 1:
                {
                    bookslist();
                    break;
                }
                case 2:
                {
                    borrowbook();
                    break;
                }
                case 3:
                {
                    returnbook();
                    break;
                }
                case 4:
                {
                    return;
                }
                default:
                {
                    cout << "Wrong Number......Try Again \n";

                }
                }

            }



        }


    }
    else
        cout << "Wrong Number \n";

}
//===============main menu==================
void main_page()
{
    while (true)
    {

        int choice;
        cout << "\n------------------------------- Library Mangement System : Main Menu ---------------------------------\n";
        cout << "1: Login AS a Admin \n";
        cout << "2: Login/Signup As a Student  \n";
        cout << "3: Exit \n";
        cout << "Enter a Choice \n";
        cout << "\n--------------------------------------------------------------------------------------------------------\n";

       
        if (!(cin >> choice)) {
            cout << "Error: Please enter a valid number (1, 2, or 3).\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            string usrname, paswrd;
            cout << "Enter Your User Name \n";
            cin >> usrname;
            cout << "Enter Your Password \n";
            cin >> paswrd;
            if (paswrd == Admin_password && usrname == Admin_Username)
            {
                Admin_interface();
            }
            else
            {
                cout << "Wrong Admin Data \n";
            }
            break;
        }
        case 2:
        {
            student_interface();
            break;
        }
        case 3:
        {
            return;
        }
        default:
            cout << "Try Again \n";
        }
    }
}
int main()
{
    load_book();
    if (total_books == 0) {
        loadDefaultBooks();
    }
    main_page();
    return 0;
}
