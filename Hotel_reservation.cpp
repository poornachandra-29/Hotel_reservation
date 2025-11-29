#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <map>
#include <cmath>

using namespace std;

class Exception;
class Customer;
class RoomCustomer;
class Employee;
class Room;
class RoomService;
class SelectEmployee;
class Hotel;

class Exception {
public:
    int errNo;
    string msg;
    Exception(int errNo, string msg) { this->errNo = errNo; this->msg = msg; }
    void what() { cout << "\t\t" << errNo << " :: " << msg << endl; }
};

class Room {
public:
    string roomType;
    int noOfBeds;
    double rent;
    int roomNo;
    int status; 

    Room(string roomType, int noOfBeds, double rent, int roomNo) {
        this->roomType = roomType;
        this->noOfBeds = noOfBeds;
        this->rent = rent;
        this->roomNo = roomNo;
        this->status = 0;
    }
    Room() { status = 0; }

    void displayDetail() {
        cout << "Room Number :: " << this->roomNo << endl;
        cout << "Room Type :: " << this->roomType << endl;
        cout << "Number of Beds :: " << this->noOfBeds << endl;
        cout << "Rent :: " << this->rent << endl;
        if (status == 1) cout << " Occupied \n";
        else cout << "Vacant \n";
    }
};

class Customer {
public:
    string custName;
    string custAddress;
    string custID;
    long int custPhone;
    string custEmail;
    string checkInTime;        
    time_t checkInTimestamp;   
    int status;
    Customer() {
        time_t c = time(0);
        string dt = ctime(&c);
        this->custName = " ";
        this->custAddress = " ";
        this->custID = " ";
        this->custPhone = 0L;
        this->custEmail = " ";
        this->checkInTime = dt;
        this->checkInTimestamp = c;
        status = 0;
    }

    
    void setData() {
        time_t now = time(0);
        string dt = ctime(&now);
        this->checkInTime = dt;
        this->checkInTimestamp = now;
        ofstream customer;
        customer.open("Customer.txt", ios::app);
        cout << "Enter your Name :\n";
        cin >> this->custName;
        customer << "Name ::" << this->custName << "\n";

        cout << "Enter your Address :\n";
        cin >> this->custAddress;
        customer << "Address ::" << this->custAddress << "\n";

        cout << "Enter your Phone number :\n";
        cin >> this->custPhone;
        customer << "Phone ::" << this->custPhone << "\n";

        cout << "Enter your Email :\n";
        cin >> this->custEmail;
        customer << "Email ::" << this->custEmail << "\n";

        if (!this->custID.empty())
            customer << "CustomerID ::" << this->custID << "\n";
        customer << "CheckInTime ::" << this->checkInTime << "\n\n";
        customer.close();
    }

    virtual void printCustomer() {
        cout << "Name :: " << this->custName << endl;
        cout << "Address :: " << this->custAddress << endl;
        cout << "ID :: " << custID << endl;
        cout << "Phone Number :: " << custPhone << endl;
        cout << "Email :: " << custEmail << endl;
        cout << "Check-In Time ::" << this->checkInTime << endl;
    }

    virtual void viewTotalBill() {}
    virtual void allocateRoom(Room r1) {}
    virtual void checkOut() {}
    virtual ~Customer() {}
};

class RoomCustomer : public Customer {
public:
    double rbill;
    Room r;
    int bookStatus;
    RoomCustomer() { rbill = 0; bookStatus = 0; }

    void allocateRoom(Room r1) override {
        this->r = r1;        
        this->bookStatus = 1;
    }

    void printCustomer() override {
        Customer::printCustomer();
        if (r.status == 1 && bookStatus == 1) {
            cout << "Check-In Time :: " << checkInTime << endl;
            cout << "Room type :: " << r.roomType << endl;
            cout << "Room Number :: " << r.roomNo << endl;
        }
    }

    void viewTotalBill() override {
        time_t now = time(0);
        double hours = difftime(now, this->checkInTimestamp) / 3600.0; 
        if (hours < 0) hours = 0; 

        double rent = r.rent;
        double bill = 0.0;
        string checkoutTimeStr = ctime(&now);

        if (hours <= 24.0) {
            bill = rent;
        } else {
            double extraHours = hours - 24.0;
            double extraDays = ceil(extraHours / 24.0); 
            bill = rent + extraDays * (2.0 * rent);
        }

        cout << fixed << setprecision(2);
        cout << "Check-In Time :: " << this->checkInTime;
        cout << "Checkout Time  :: " << checkoutTimeStr;
        cout << "Total Hours stayed (approx) : " << hours << " hrs\n";
        cout << "Bill :: " << bill << endl;
        this->rbill = bill;
    }

    void checkOut() override {          
        cout << "Your bill is " << this->rbill << "/-" << endl;
        this->rbill = 0;
        this->r.status = 0;
        cout << "Thank You! Visit Again.\n" << endl;
    }
};

class Employee {
public:
    virtual void performDuty() = 0;
    virtual ~Employee() {}
};

class RoomService : public Employee {
public:
    void performDuty() override {
        cout << "Employee XYZ arriving at your doorstep...\n\n";
    }
    virtual ~RoomService() {}
};

class SelectEmployee {
    Employee *e;
public:
    SelectEmployee(Employee *e1) { e = e1; }
    void performDuty() { e->performDuty(); }
};

class Hotel {
private:
    static Hotel *instanceHotel;
    string hotelName;
    string hotelAddress;
public:
    Employee *employee[5];
    Room room[6];
    Customer *customer[5];

private:
    Hotel(string hname, string add) {
        this->hotelName = hname;
        this->hotelAddress = add;
        for (int i = 0; i < 5; ++i) this->customer[i] = nullptr;
        for (int i = 0; i < 5; ++i) this->employee[i] = nullptr;
    }

public:
    static Hotel *getHotel() {
        if (!instanceHotel)
            instanceHotel = new Hotel("THE C++ HOTEL", "AMARAVATI");
        return instanceHotel;
    }

    void setHotel(Room rs[6]) {
        for (int i = 0; i < 6; ++i) this->room[i] = rs[i];
    }

    void generateID(Customer *c) {
        static const char m[] = "abcdefghijklmnopqrstuvwxyz";
        for (int i = 0; i < 6; i++) {
            c->custID = c->custID + m[rand() % (sizeof(m) - 1)];
        }
    }

    
    int findCustomerIndexByName(const string &name) {
        for (int i = 0; i < 5; ++i) {
            if (customer[i] != nullptr) {
                if (customer[i]->custName == name) return i;
            }
        }
        return -1;
    }

    Room &getRoomRef(int rno) {
        for (int i = 0; i < 6; ++i) {
            if (room[i].roomNo == rno) return room[i];
        }
        throw Exception(7, "Room not found");
    }

    
    void displayAvailble() {
        cout << "\n\n----------------------------------------------Room Details----------------------------------------------\n\n";
        map<string, int> availableCount;
        map<string, int> totalCount;
        for (int i = 0; i < 6; i++) {
            totalCount[room[i].roomType] += 1;
            if (room[i].status == 0) availableCount[room[i].roomType] += 1;
        }
        cout << setw(30) << "Room Type" << setw(20) << "Available" << setw(15) << "Total\n";
        for (auto &p : totalCount) {
            string type = p.first;
            int tot = p.second;
            int avail = 0;
            if (availableCount.find(type) != availableCount.end()) avail = availableCount[type];
            cout << setw(30) << type << setw(20) << avail << setw(15) << tot << "\n";
        }
        cout << "\n\nDetailed available rooms:\n";
        cout << setw(25) << "Room Type" << setw(25) << "Number of Beds" << setw(25) << "Rent" << setw(25) << "Room Number\n";
        for (int i = 0; i < 6; i++) {
            if (room[i].status == 0) {
                cout << setw(25) << room[i].roomType;
                cout << setw(25) << room[i].noOfBeds;
                cout << setw(25) << room[i].rent;
                cout << setw(25) << room[i].roomNo << "\n";
            }
        }
        cout << "\n\n";
    }

    void bookRoom(int r) {
        for (int i = 0; i < 6; i++) {
            if (room[i].roomNo == r) room[i].status = 1;
        }
    }

    void vacateRoom(int rno) {
        int j = 0;
        for (int i = 0; i < 6; i++) {
            if (room[i].roomNo == rno) {
                j = 1;
                room[i].status = 0;
                cout << "Thank You! Visit Again.\n" << endl;
            }
        }
        if (j == 0) throw Exception(8, "Sorry! Room Not Found, or occupied at the moment\n");
    }

    void askFeedback() {
        int f;
        string cname;
        ofstream feedback;
        feedback.open("feedback.txt", ios::app);
        feedback << "Customer Name\t : ";
        cout << "Enter your Name\n";
        cin >> cname;
        feedback << cname << "\t\t\t";
        cout << " Thanks for your time! \n How likely are you to recommend Hotel Rennaisance to a Friend or Colleague? \n Rate on a scale of 1-10\n";
        cin >> f;
        feedback << "Feedback\t: ";
        feedback << f << "\n";
        feedback.close();
        cout << " Thanks for your valuable feedback!" << endl;
    }

    void getCustomerData(Customer *c) {
        cout << " Name :: " << c->custName << endl;
        cout << " Address :: " << c->custAddress << endl;
        cout << " Phone :: " << c->custPhone << endl;
        cout << " Email :: " << c->custEmail << endl;
        cout << " Check-In Time:: " << c->checkInTime << endl;
    }
};

Hotel *Hotel::instanceHotel = 0;

int main() {
    srand((unsigned)time(nullptr)); 

    ifstream file("Description.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            printf("%s\n", line.c_str());
        }
        file.close();
    }

    cout << "\n";
    int ch, i, o, ch1, rno;
    Room r2;
    Hotel *Rennaisance = Hotel::getHotel(); 
    Customer *c[5];

    Room rm[6] = {
        Room("Deluxe", 2, 3500, 1),
        Room("AC", 1, 5500, 2),
        Room("Non AC", 2, 2500, 3),
        Room("AC", 2, 3500, 4),
        Room("Deluxe", 2, 3500, 5),
        Room("Deluxe", 3, 4500, 6)
    };

    SelectEmployee *e = nullptr;
    Rennaisance->setHotel(rm);

    
    for (int k = 0; k < 5; ++k) c[k] = nullptr;

    while (1) {
        for (i = 0; i < 5; i++) {
            try {
            level2:
                cout << "Enter \n\t1. Accomadation\n\t2. Exit\n";
                cin >> ch;
                if (ch == 1) {
                    
                    string incomingName;
                    cout << "Enter your Name (for lookup or new):\n";
                    cin >> incomingName;

                    int foundIdx = Rennaisance->findCustomerIndexByName(incomingName);

                    if (foundIdx != -1) {
                        
                        i = foundIdx; 
                        cout << "Welcome back, " << Rennaisance->customer[i]->custName << "!\n";
                    } else {
                        // New customer: create at current i
                        Rennaisance->customer[i] = new RoomCustomer;
                        Rennaisance->generateID(Rennaisance->customer[i]);
                        cout << "Enter Your details\n";
                        Rennaisance->customer[i]->custName = incomingName; 
                        Rennaisance->customer[i]->setData();
                    }

                level1:
                    cout << "Enter \n\t\t1. To Display Rooms \n\t\t2. To Book a Room \n\t\t3. To Vacate Room \n\t\t4. To Get Invoice  \n\t\t5. Not Satisfied? \n\t\t6. Cancel Booking \n\t\t7. Give Feedback \n\t\t8. Back\n\n";
                    cin >> ch1;
                    switch (ch1) {
                        case 1:
                            Rennaisance->displayAvailble();
                            goto level1;
                        case 2:
                            if (Rennaisance->customer[i]->status) {
                                cout << "\n\n-----------------------------------------------------------------------------------------\n\n";
                                throw Exception(1, "Sorry! You Cannot Book more than one room!\n");
                            } else {
                                Rennaisance->customer[i]->status = 1;
                                Rennaisance->displayAvailble();
                                cout << "Enter Room No\n";
                                cin >> rno;
                                Rennaisance->bookRoom(rno);

                                
                                time_t nowBooking = time(0);
                                Rennaisance->customer[i]->checkInTimestamp = nowBooking;
                                Rennaisance->customer[i]->checkInTime = ctime(&nowBooking);

                                cout<<"Room booked successfully!\n";
                                
                                try {
                                    Room &roomRef = Rennaisance->getRoomRef(rno);
                                    r2 = roomRef; 
                                    Rennaisance->customer[i]->allocateRoom(r2);
                                } catch (Exception &ex) {
                                    ex.what();
                                }

                                
                                {
                                    time_t t = time(0);
                                    string ts = ctime(&t);
                                    ofstream roomLog("room.txt", ios::app);
                                    if (roomLog.is_open()) {
                                        roomLog << "Occupied\tCustomerID: " << Rennaisance->customer[i]->custID
                                                << "\tName: " << Rennaisance->customer[i]->custName
                                                << "\tRoom: " << rno
                                                << "\tTime: " << ts;
                                        roomLog << "\n";
                                        roomLog.close();
                                    }
                                }
                            }
                            goto level1;
                        case 3:
                            if (!Rennaisance->customer[i]->status) {
                                cout << "\n\n-----------------------------------------------------------------------------------------\n\n";
                                throw Exception(3, "Cannot vacate a book unless booked\n");
                            } else {
                                Rennaisance->customer[i]->status = 0;
                                cout << "Enter Room No\n";
                                cin >> rno;
                                Rennaisance->vacateRoom(rno);
                                cout << "Room vacated\n";

                                
                                {
                                    time_t t = time(0);
                                    string ts = ctime(&t);
                                    ofstream roomLog("room.txt", ios::app);
                                    if (roomLog.is_open()) {
                                        roomLog << "Left\tCustomerID: " << Rennaisance->customer[i]->custID
                                                << "\tName: " << Rennaisance->customer[i]->custName
                                                << "\tRoom: " << rno
                                                << "\tTime: " << ts;
                                        roomLog << "\n";
                                        roomLog.close();
                                    }
                                }
                            }
                            goto level1;
                        case 4:
                            if (!Rennaisance->customer[i]->status) {
                                cout << "\n\n------------------------------------------------------------------------------------------\n\n";
                                throw Exception(2, "Cannot get Invoice Details unless you book a Room\n");
                            } else {
                                cout << "\n\n-----------------------------------------------------------------\n\n";
                                Rennaisance->customer[i]->printCustomer();
                                Rennaisance->customer[i]->viewTotalBill();
                                cout << "\n\n-----------------------------------------------------------------\n\n";
                                goto level1;
                            }
                        case 5:
                            if (!Rennaisance->customer[i]->status) {
                                cout << "\n\n--------------------------------------------------------------------------------------------\n\n";
                                throw Exception(2, "Cannot call Room Service Unless you book a Room\n");
                            } else {
                                e = new SelectEmployee(new RoomService);
                                e->performDuty();
                                delete e;
                                e = nullptr;
                            }
                            goto level1;
                        case 6:
                            if (!Rennaisance->customer[i]->status) {
                                cout << "\n\n-----------------------------------------------------------------------------------\n\n";
                                throw Exception(2, "No Room Booked\n");
                            } else {
                                Rennaisance->customer[i]->status = 0;
                                cout << "Enter Room No\n";
                                cin >> rno;
                                Rennaisance->vacateRoom(rno);
                                cout << "Cancellation Successful!\n";

                                
                                {
                                    time_t t = time(0);
                                    string ts = ctime(&t);
                                    ofstream roomLog("room.txt", ios::app);
                                    if (roomLog.is_open()) {
                                        roomLog << "Left\tCustomerID: " << Rennaisance->customer[i]->custID
                                                << "\tName: " << Rennaisance->customer[i]->custName
                                                << "\tRoom: " << rno
                                                << "\tTime: " << ts;
                                        roomLog << "\n";
                                        roomLog.close();
                                    }
                                }
                            }
                            goto level1;
                        case 7:
                            if (!Rennaisance->customer[i]->status) {
                                cout << "\n\n-----------------------------------------------------------------------------------\n\n";
                                throw Exception(2, "No active booking - cannot give feedback\n");
                            } else
                                Rennaisance->askFeedback();
                            goto level1;
                        case 8:
                            goto level2;
                        default:
                            cout << "Invalid option\n";
                            goto level1;
                    } // switch
                } // if ch==1

                else if (ch == 2) {
                    exit(0);
                } else {
                    cout << "-----------------------------------------------------------------------------------\n\n";
                    throw Exception(5, "INVALID INPUT\n");
                }
                goto level2;
            } // try
            catch (Exception eh) {
                eh.what();
                cout << "-----------------------------------------------------------------------------------\n\n";
            }
        } // for i
    } // while
    return 0;
}
