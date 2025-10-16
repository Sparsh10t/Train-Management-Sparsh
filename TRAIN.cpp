#include <iostream>
#include <string>
using namespace std;

// Global variables to store data
string trainNames[5] = {"Rajdhani Express", "Shatabdi Express", "Duronto Express", "Garib Rath", "Vande Bharat"};
int trainNumbers[5] = {12345, 12346, 12347, 12348, 12349};
string sources[5] = {"Delhi", "Chennai", "Kolkata", "Mumbai", "Delhi"};
string destinations[5] = {"Mumbai", "Bangalore", "Delhi", "Pune", "Varanasi"};
int totalSeats[5] = {100, 80, 120, 150, 90};
int availableSeats[5] = {100, 80, 120, 150, 90};
double prices[5] = {1500, 800, 1200, 500, 2000};

// Passenger booking data
string passengerNames[100];
int passengerAges[100];
string passengerGenders[100];
int ticketNumbers[100];
int bookedTrains[100];
int bookedSeats[100];
int totalBookings = 0;
int ticketCounter = 1000;

// Function to display all trains
void showAllTrains() {
    cout << "\n========== AVAILABLE TRAINS ==========\n";
    for(int i = 0; i < 5; i++) {
        cout << "\nTrain " << (i+1) << ":\n";
        cout << "Train Number: " << trainNumbers[i] << endl;
        cout << "Train Name: " << trainNames[i] << endl;
        cout << "From: " << sources[i] << " To: " << destinations[i] << endl;
        cout << "Available Seats: " << availableSeats[i] << "/" << totalSeats[i] << endl;
        cout << "Price: Rs. " << prices[i] << endl;
        cout << "--------------------------------------\n";
    }
}

// Function to search train
void searchTrain() {
    int trainNo;
    cout << "\nEnter Train Number: ";
    cin >> trainNo;
    
    int found = -1;
    for(int i = 0; i < 5; i++) {
        if(trainNumbers[i] == trainNo) {
            found = i;
            break;
        }
    }
    
    if(found != -1) {
        cout << "\nTrain Found!\n";
        cout << "Train Number: " << trainNumbers[found] << endl;
        cout << "Train Name: " << trainNames[found] << endl;
        cout << "From: " << sources[found] << " To: " << destinations[found] << endl;
        cout << "Available Seats: " << availableSeats[found] << endl;
        cout << "Price: Rs. " << prices[found] << endl;
    } else {
        cout << "\nTrain not found!\n";
    }
}

// Function to book ticket
void bookTicket() {
    string name, gender;
    int age, trainNo, seats;
    
    cout << "\n========== BOOK TICKET ==========\n";
    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);
    
    cout << "Enter age: ";
    cin >> age;
    
    cout << "Enter gender (M/F): ";
    cin >> gender;
    
    cout << "Enter train number: ";
    cin >> trainNo;
    
    cout << "Enter number of seats: ";
    cin >> seats;
    
    // Find train
    int trainIndex = -1;
    for(int i = 0; i < 5; i++) {
        if(trainNumbers[i] == trainNo) {
            trainIndex = i;
            break;
        }
    }
    
    if(trainIndex == -1) {
        cout << "\nTrain not found!\n";
        return;
    }
    
    // Check seats
    if(availableSeats[trainIndex] < seats) {
        cout << "\nSorry! Only " << availableSeats[trainIndex] << " seats available.\n";
        return;
    }
    
    // Book ticket
    availableSeats[trainIndex] = availableSeats[trainIndex] - seats;
    ticketCounter++;
    
    // Save passenger details
    passengerNames[totalBookings] = name;
    passengerAges[totalBookings] = age;
    passengerGenders[totalBookings] = gender;
    ticketNumbers[totalBookings] = ticketCounter;
    bookedTrains[totalBookings] = trainNo;
    bookedSeats[totalBookings] = seats;
    totalBookings++;
    
    // Calculate price
    double totalPrice = seats * prices[trainIndex];
    
    // Show ticket
    cout << "\n========== TICKET BOOKED ==========\n";
    cout << "Ticket Number: " << ticketCounter << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Gender: " << gender << endl;
    cout << "Train: " << trainNames[trainIndex] << endl;
    cout << "Seats: " << seats << endl;
    cout << "Total Price: Rs. " << totalPrice << endl;
    cout << "===================================\n";
    cout << "Booking successful! Have a safe journey!\n";
}

// Function to cancel ticket
void cancelTicket() {
    int ticketNo;
    cout << "\nEnter ticket number: ";
    cin >> ticketNo;
    
    int found = -1;
    for(int i = 0; i < totalBookings; i++) {
        if(ticketNumbers[i] == ticketNo) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        cout << "\nTicket not found!\n";
        return;
    }
    
    // Find train and add seats back
    int trainNo = bookedTrains[found];
    int seats = bookedSeats[found];
    
    for(int i = 0; i < 5; i++) {
        if(trainNumbers[i] == trainNo) {
            availableSeats[i] = availableSeats[i] + seats;
            break;
        }
    }
    
    // Remove booking
    for(int i = found; i < totalBookings - 1; i++) {
        passengerNames[i] = passengerNames[i + 1];
        passengerAges[i] = passengerAges[i + 1];
        passengerGenders[i] = passengerGenders[i + 1];
        ticketNumbers[i] = ticketNumbers[i + 1];
        bookedTrains[i] = bookedTrains[i + 1];
        bookedSeats[i] = bookedSeats[i + 1];
    }
    totalBookings--;
    
    cout << "\nTicket cancelled successfully!\n";
}

// Function to view all tickets
void viewTickets() {
    if(totalBookings == 0) {
        cout << "\nNo tickets booked yet.\n";
        return;
    }
    
    cout << "\n========== YOUR TICKETS ==========\n";
    for(int i = 0; i < totalBookings; i++) {
        cout << "\nTicket " << (i+1) << ":\n";
        cout << "Ticket Number: " << ticketNumbers[i] << endl;
        cout << "Name: " << passengerNames[i] << endl;
        cout << "Age: " << passengerAges[i] << endl;
        cout << "Gender: " << passengerGenders[i] << endl;
        cout << "Train Number: " << bookedTrains[i] << endl;
        cout << "Seats: " << bookedSeats[i] << endl;
        cout << "----------------------------------\n";
    }
}

// Main function
int main() {
    int choice;
    
    cout << "\n*****************************************\n";
    cout << "    RAILWAY TICKET BOOKING SYSTEM\n";
    cout << "*****************************************\n";
    
    while(true) {
        cout << "\n--- MENU ---\n";
        cout << "1. Show All Trains\n";
        cout << "2. Search Train\n";
        cout << "3. Book Ticket\n";
        cout << "4. Cancel Ticket\n";
        cout << "5. View My Tickets\n";
        cout << "6. Exit\n";
        cout << "\nEnter choice: ";
        cin >> choice;
        
        if(choice == 1) {
            showAllTrains();
        }
        else if(choice == 2) {
            searchTrain();
        }
        else if(choice == 3) {
            bookTicket();
        }
        else if(choice == 4) {
            cancelTicket();
        }
        else if(choice == 5) {
            viewTickets();
        }
        else if(choice == 6) {
            cout << "\nThank you! Goodbye!\n";
            break;
        }
        else {
            cout << "\nWrong choice! Try again.\n";
        }
    }
    
    return 0;
}