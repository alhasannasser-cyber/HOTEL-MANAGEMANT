#include <iostream>
#include <string>
using namespace std;

void adminLogin();
void adminMenu();
void customerLogin();
void customerRegistration();
void customerMenu();
void ViewAvailableRooms();
void BookRoom();
void ViewMyBookings();
void CancelBooking();

                                                             //CUSTOMER DATA
string customerUsername[10];
string customerPassword[10];
int customerCount=0;
int CurrentCustomer=-1;
int CustomerBooking[10];   // room number the customer booked, -1 = no booking

                                                             //ROOM DATA (used by admin and customer)
int    roomNumbers[50]={100,101,102,103,104,210};
string roomTypes[50]={"Single","Single","Double","Double","Suite","Suite"};
double roomPrices[50]={3000,3300,4200,5000,6500,5900};
bool   roomAvailable[50]={true,true,true,true,true,true};
int    roomCount=6;

                                                             //BOOKING DATA
string bookingCustomers[200];
int    bookingRooms[200];
int    bookingNights[200];
double bookingTotals[200];
string bookingStatus[200];   // "Booked" or "Checked Out" or "Cancelled"
int    bookingCount=0;

int main()
{
    int choice = 0;

    while (choice != 4)
    {
        cout << "\n================================\n";
        cout << "    HOTEL MANAGEMENT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Admin Login\n";
        cout << "2. Customer Login\n";
        cout << "3. Customer Registration\n";
        cout << "4. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) // if the user types a letter
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice)
        {
            case 1:
                adminLogin();
                break;

            case 2:
                customerLogin();
                break;

            case 3:
                customerRegistration();
                break;

            case 4:
                cout << "Thank you for using our system!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}
                                                             //ADMIN
void adminLogin()
{
    string username;
    string password;

    for (int i = 1; i <= 3; i++)
    {
        cout << "\n===== ADMIN LOGIN =====\n";

        cout << "Enter username: ";
        cin >> username;

        cout << "Enter password: ";
        cin >> password;

        if (username == "admin" && password == "123123")
        {
            cout << "Login successful!\n";
            adminMenu();
            return;
        }
        else
        {
            cout << "Wrong username or password!\n";
        }
    }

    cout << "Access denied!\n";
}

void adminMenu()
{
    int choice = 0;

    while (choice != 5)
    {
        cout << "\n===== ADMIN DASHBOARD =====\n";
        cout << "1. Manage Rooms\n";
        cout << "2. View Bookings\n";
        cout << "3. Check-in / Check-out\n";
        cout << "4. Revenue Report\n";
        cout << "5. Logout\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice)
        {
            case 1:
            {
                int roomChoice = 0;

                while (roomChoice != 4)
                {
                    cout << "\n===== MANAGE ROOMS =====\n";
                    cout << "1. Add Room\n";
                    cout << "2. View Rooms\n";
                    cout << "3. Delete Room\n";
                    cout << "4. Back\n";

                    cout << "Enter your choice: ";
                    cin >> roomChoice;

                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        roomChoice = 0;
                    }

                    switch (roomChoice)
                    {
                        case 1:
                        {
                            int number;
                            string type;
                            double price;
                            bool exists = false;

                            if (roomCount == 50)
                            {
                                cout << "Sorry, no more space for rooms!\n";
                                break;
                            }

                            cout << "\nEnter room number: ";
                            cin >> number;

                            if (cin.fail())
                            {
                                cin.clear();
                                cin.ignore(1000, '\n');
                                cout << "Invalid input! Please enter a number.\n";
                                break;
                            }

                            for (int i = 0; i < roomCount; i++)
                            {
                                if (roomNumbers[i] == number)
                                {
                                    exists = true;
                                }
                            }

                            if (exists)
                            {
                                cout << "This room already exists!\n";
                                break;
                            }

                            cout << "Enter room type (Single/Double/Suite): ";
                            cin >> type;

                            cout << "Enter price per night: ";
                            cin >> price;

                            if (cin.fail())
                            {
                                cin.clear();
                                cin.ignore(1000, '\n');
                                cout << "Invalid input! Please enter a number.\n";
                                break;
                            }

                            if (price <= 0)
                            {
                                cout << "Invalid room price!\n";
                                break;
                            }

                            roomNumbers[roomCount] = number;
                            roomTypes[roomCount] = type;
                            roomPrices[roomCount] = price;
                            roomAvailable[roomCount] = true;
                            roomCount++;

                            cout << "Room added successfully!\n";
                            break;
                        }

                        case 2:
                            if (roomCount == 0)
                            {
                                cout << "\nNo rooms yet.\n";
                            }
                            else
                            {
                                cout << "\nNumber\tType\tPrice\tStatus\n";
                                cout << "--------------------------------\n";

                                for (int i = 0; i < roomCount; i++)
                                {
                                    cout << roomNumbers[i] << "\t";
                                    cout << roomTypes[i] << "\t";
                                    cout << roomPrices[i] << "\t";

                                    if (roomAvailable[i])
                                        cout << "Available\n";
                                    else
                                        cout << "Booked\n";
                                }
                            }
                            break;

                        case 3:
                        {
                            int number;
                            int index = -1;

                            cout << "\nEnter room number to delete: ";
                            cin >> number;

                            if (cin.fail())
                            {
                                cin.clear();
                                cin.ignore(1000, '\n');
                                cout << "Invalid input! Please enter a number.\n";
                                break;
                            }

                            for (int i = 0; i < roomCount; i++)
                            {
                                if (roomNumbers[i] == number)
                                {
                                    index = i;
                                }
                            }

                            if (index == -1)
                            {
                                cout << "Room not found!\n";
                                break;
                            }

                            if (roomAvailable[index] == false)
                            {
                                cout << "Cannot delete a booked room!\n";
                                break;
                            }

                            for (int j = index; j < roomCount - 1; j++)
                            {
                                roomNumbers[j] = roomNumbers[j + 1];
                                roomTypes[j] = roomTypes[j + 1];
                                roomPrices[j] = roomPrices[j + 1];
                                roomAvailable[j] = roomAvailable[j + 1];
                            }

                            roomCount--;
                            cout << "Room deleted successfully!\n";
                            break;
                        }

                        case 4:
                            cout << "Going back...\n";
                            break;

                        default:
                            cout << "Invalid choice!\n";
                    }
                }
                break;
            }

            case 2:
                if (bookingCount == 0)
                {
                    cout << "\nNo bookings yet.\n";
                }
                else
                {
                    cout << "\nCustomer\tRoom\tNights\tTotal\tStatus\n";
                    cout << "------------------------------------------------\n";

                    for (int i = 0; i < bookingCount; i++)
                    {
                        cout << bookingCustomers[i] << "\t\t";
                        cout << bookingRooms[i] << "\t";
                        cout << bookingNights[i] << "\t";
                        cout << bookingTotals[i] << "\t";
                        cout << bookingStatus[i] << endl;
                    }

                    cout << "\nTotal bookings: " << bookingCount << endl;
                }
                break;

            case 3:
            {
                int number;
                int index = -1;
                bool anyGuest = false;

                // show the customers who are checked in now
                cout << "\n===== CHECKED-IN CUSTOMERS =====\n";
                for (int i = 0; i < bookingCount; i++)
                {
                    if (bookingStatus[i] == "Booked")
                    {
                        cout << "Room " << bookingRooms[i] << " - " << bookingCustomers[i] << endl;
                        anyGuest = true;
                    }
                }

                if (anyGuest == false)
                {
                    cout << "No customers are checked in.\n";
                    break;
                }

                cout << "\nEnter room number to check out: ";
                cin >> number;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input! Please enter a number.\n";
                    break;
                }

                for (int i = 0; i < bookingCount; i++) // find the booking of this room
                {
                    if (bookingRooms[i] == number && bookingStatus[i] == "Booked")
                    {
                        index = i;
                    }
                }

                if (index == -1)
                {
                    cout << "No customer in this room!\n";
                    break;
                }

                bookingStatus[index] = "Checked Out";

                for (int i = 0; i < roomCount; i++) // make the room available again
                {
                    if (roomNumbers[i] == number)
                    {
                        roomAvailable[i] = true;
                    }
                }

                for (int i = 0; i < customerCount; i++) // the customer can book again
                {
                    if (customerUsername[i] == bookingCustomers[index])
                    {
                        CustomerBooking[i] = -1;
                    }
                }

                cout << bookingCustomers[index] << " checked out from room " << number << ".\n";
                break;
            }

            case 4:
            {
                double revenue = 0;

                for (int i = 0; i < bookingCount; i++)
                {
                    if (bookingStatus[i] != "Cancelled") // cancelled bookings are not paid
                    {
                        revenue = revenue + bookingTotals[i];
                    }
                }

                cout << "\n===== REVENUE REPORT =====\n";
                cout << "Total bookings: " << bookingCount << endl;
                cout << "Total revenue: " << revenue << endl;
                break;
            }

            case 5:
                cout << "Logging out...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
                                                             //CUSTOMER
void customerRegistration()
{
    if(customerCount==10)
    {
        cout<<"Registration Full!\n";
        return;
    }

    string username;
    string password;

    cout<<"\n=========== CUSTOMER REGISTRATION ===========\n";

    cout<<"Enter Username (no spaces): ";
    cin>>username;

    for(int i=0;i<customerCount;i++)
    {
        if(username==customerUsername[i])
        {
            cout<<"Username Already Exists!\n";
            return;
        }
    }

    cout<<"Enter Password (no spaces): ";
    cin>>password;

    customerUsername[customerCount]=username;
    customerPassword[customerCount]=password;

    CustomerBooking[customerCount]=-1;
    customerCount++;

    cout<<"Registration Successful.\n";
}

void customerLogin()
{
    string username;
    string password;
    bool found;

    if(customerCount==0)
    {
        cout<<"\nNo Customer Accounts Found. Please Register First.\n";
        return;
    }

    for(int i=1;i<=3;i++) // it give the user 3 attempt
    {
        found=false;

        cout<<"\n========CUSTOMER LOGIN=======\n";

        cout<<"Enter Username: ";
        cin>>username;

        cout<<"Enter Password: ";
        cin>>password;

        for(int j=0;j<customerCount;j++) // check if the username and password match an account
        {
            if(username==customerUsername[j] &&
               password==customerPassword[j])
            {
                found=true;
                CurrentCustomer=j;
                break;
            }
        }

        if(found==true)
        {
            cout<<"Login Successful.\n";
            customerMenu();
            return;
        }
        else
        {
            cout<<"Wrong Username Or Password.\n";
        }
    }

    cout<<"Access Denied.\n";
}

void customerMenu()
{
    int choice=0;

    while(choice!=5)
    {
        cout<<"\n===== CUSTOMER MENU =====\n";
        cout<<"1. View Available Rooms\n";
        cout<<"2. Book A Room\n";
        cout<<"3. View My Booking\n";
        cout<<"4. Cancel Booking\n";
        cout<<"5. Logout\n";

        cout<<"Enter Your Choice: ";
        cin>>choice;

        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            choice=0;
        }

        switch(choice)
        {
            case 1:
                ViewAvailableRooms();
                break;

            case 2:
                BookRoom();
                break;

            case 3:
                ViewMyBookings();
                break;

            case 4:
                CancelBooking();
                break;

            case 5:
                cout<<"Logging out\n";
                CurrentCustomer=-1;
                break;

            default:
                cout<<"Invalid Choice.\n";
        }
    }
}

void ViewAvailableRooms(){
    bool found=false;

    cout<<"\n=====AVAILABLE ROOMS=====\n";

    for(int i=0;i<roomCount;i++){
        if(roomAvailable[i]==true){ //check the non booked rooms
            cout<<"Room Number:"<<roomNumbers[i]<<endl;
            cout<<"Room Type:"<<roomTypes[i]<<endl;
            cout<<"Room Price:"<<roomPrices[i]<<"\n"<<endl;
            found=true;
        }
    }

    if(found==false){
        cout<<"No Available Rooms.\n";
    }
}

void BookRoom(){
    int room;
    int nights;
    int index=-1;

    if(CustomerBooking[CurrentCustomer]!=-1){
        cout<<"You Already Have A Booking.\n";
        return;
    }

    if(bookingCount==200){
        cout<<"Booking List Is Full.\n";
        return;
    }

    cout<<"\n=====BOOK A ROOM=====\n";
    ViewAvailableRooms();

    cout<<"Enter Room Number: ";
    cin>>room;

    if(cin.fail()){
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<"Invalid Input! Please Enter A Number.\n";
        return;
    }

    for(int i=0;i<roomCount;i++){ //find the room
        if(roomNumbers[i]==room){
            index=i;
        }
    }

    if(index==-1){
        cout<<"Invalid Room Number.\n";
        return;
    }

    if(roomAvailable[index]==false){
        cout<<"Room Already Booked.\n";
        return;
    }

    cout<<"Enter Number Of Nights: ";
    cin>>nights;

    if(cin.fail()){
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<"Invalid Input! Please Enter A Number.\n";
        return;
    }

    if(nights<=0){
        cout<<"Invalid Number Of Nights.\n";
        return;
    }

    roomAvailable[index]=false;
    CustomerBooking[CurrentCustomer]=room;

    //save the booking so the admin can see it
    bookingCustomers[bookingCount]=customerUsername[CurrentCustomer];
    bookingRooms[bookingCount]=room;
    bookingNights[bookingCount]=nights;
    bookingTotals[bookingCount]=nights*roomPrices[index];
    bookingStatus[bookingCount]="Booked";
    bookingCount++;

    cout<<"\n=====BOOKING DETAILS=====\n";
    cout<<"Room Number:"<<room<<endl;
    cout<<"Room Type:"<<roomTypes[index]<<endl;
    cout<<"Price Per Night:"<<roomPrices[index]<<endl;
    cout<<"Number Of Nights:"<<nights<<endl;
    cout<<"Total Payment:"<<nights*roomPrices[index]<<endl;
    cout<<"Room Booked Successfully.\n";
}

void ViewMyBookings(){
    if(CustomerBooking[CurrentCustomer]==-1){
        cout<<"You Have No Booking.\n";
        return;
    }

    for(int i=0;i<bookingCount;i++){
        if(bookingCustomers[i]==customerUsername[CurrentCustomer] && bookingStatus[i]=="Booked"){
            cout<<"\n=====MY BOOKING=====\n";
            cout<<"Room Number:"<<bookingRooms[i]<<endl;
            cout<<"Number Of Nights:"<<bookingNights[i]<<endl;
            cout<<"Total Payment:"<<bookingTotals[i]<<endl;
            cout<<"Booking Confirmed.\n";
            return;
        }
    }
}

void CancelBooking(){
    cout<<"\n=====CANCEL BOOKING=====\n";

    if(CustomerBooking[CurrentCustomer]==-1){
        cout<<"You Have No Booking To Cancel.\n";
        return;
    }

    int room=CustomerBooking[CurrentCustomer];

    for(int i=0;i<roomCount;i++){ //make the room available again
        if(roomNumbers[i]==room){
            roomAvailable[i]=true;
        }
    }

    for(int i=0;i<bookingCount;i++){ //mark the booking as cancelled
        if(bookingCustomers[i]==customerUsername[CurrentCustomer] && bookingStatus[i]=="Booked"){
            bookingStatus[i]="Cancelled";
        }
    }

    CustomerBooking[CurrentCustomer]=-1;
    cout<<"Booking Cancelled Successfully.\n";
}