/**
 * CONSULTATION RESERVATION SYSTEM
 * * Description: A console-based application for managing student-instructor 
 * consultation bookings using CSV files for data persistence.
 */

#include <iostream>
#include <fstream>   // For file handling (read/write)
#include <string>
#include <vector>    // Dynamic arrays
#include <iomanip>   // For formatted output (setw)
#include <sstream>   // For string manipulation (parsing CSV)
#include <algorithm> // For transform()
#include <cstdlib>   // For system("cls")

using namespace std;

// ==========================================
// SECTION 1: CONFIGURATION & CONSTANTS
// ==========================================

const string INSTRUCTOR_PASSWORD = "admin";
const string FILE_AVAILABILITY = "available_slots.csv";
const string FILE_BOOKINGS = "appointments.csv";

// List of recognized instructors for authentication
const vector<string> AUTHORIZED_INSTRUCTORS = {
    "Russel Reyes",
    "Kielly Lara",
    "Mayling Capuno",
    "Joshua Kalaw"
};

// ==========================================
// SECTION 2: DATA STRUCTURES
// ==========================================

// Represents an open slot created by an instructor
struct AvailableSlot {
    int id;
    string instructorName;
    string date;
    string time;
    string venue;
};

// Represents a confirmed appointment booked by a student
struct Booking {
    int id;
    string studentName;
    string studentEmail;
    string instructorName;
    string date;
    string time;
    string venue;
};

// Global vectors to hold data in memory during runtime
vector<AvailableSlot> availableSlots;
vector<Booking> confirmedBookings;

// ==========================================
// SECTION 3: UTILITY FUNCTIONS
// ==========================================

// Clears the console window based on the Operating System
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Pauses execution to let the user read the output
void pause() {
    cout << "\n[Press Enter to Continue...]";
    cin.get(); 
}

// Converts a string to lowercase for case-insensitive comparison
string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// Checks if the input name matches an authorized instructor (case-insensitive)
string validateInstructorName(string input) {
    string safeInput = toLower(input);
    for (const string& officialName : AUTHORIZED_INSTRUCTORS) {
        if (toLower(officialName) == safeInput) {
            return officialName; // Return the properly formatted name
        }
    }
    return "INVALID";
}

// ==========================================
// SECTION 4: FILE HANDLING (PERSISTENCE)
// ==========================================

// Reads available_slots.csv and populates the availableSlots vector
void loadAvailability() {
    availableSlots.clear();
    ifstream file(FILE_AVAILABILITY);
    string line;
    
    if (!file.is_open()) return; // File might not exist yet, which is fine

    while (getline(file, line)) {
        stringstream ss(line);
        string segment;
        vector<string> row;
        
        // Split line by comma
        while (getline(ss, segment, ',')) {
            row.push_back(segment);
        }

        // Ensure row has correct column count to avoid crashes
        if (row.size() == 5) {
            AvailableSlot slot;
            slot.id = stoi(row[0]);
            slot.instructorName = row[1];
            slot.date = row[2];
            slot.time = row[3];
            slot.venue = row[4];
            availableSlots.push_back(slot);
        }
    }
    file.close();
}

// Reads appointments.csv and populates the confirmedBookings vector
void loadBookings() {
    confirmedBookings.clear();
    ifstream file(FILE_BOOKINGS);
    string line;
    
    if (!file.is_open()) return;

    while (getline(file, line)) {
        stringstream ss(line);
        string segment;
        vector<string> row;
        while (getline(ss, segment, ',')) row.push_back(segment);

        if (row.size() == 7) {
            Booking b;
            b.id = stoi(row[0]);
            b.studentName = row[1];
            b.studentEmail = row[2];
            b.instructorName = row[3];
            b.date = row[4];
            b.time = row[5];
            b.venue = row[6];
            confirmedBookings.push_back(b);
        }
    }
    file.close();
}

// Overwrites available_slots.csv with current vector data
void saveAvailability() {
    ofstream file(FILE_AVAILABILITY);
    if (file.is_open()) {
        for (const auto& slot : availableSlots) {
            file << slot.id << "," << slot.instructorName << "," 
                 << slot.date << "," << slot.time << "," << slot.venue << "\n";
        }
        file.close();
    }
}

// Overwrites appointments.csv with current vector data
void saveBookings() {
    ofstream file(FILE_BOOKINGS);
    if (file.is_open()) {
        for (const auto& b : confirmedBookings) {
            file << b.id << "," << b.studentName << "," << b.studentEmail << "," 
                 << b.instructorName << "," << b.date << "," << b.time << "," << b.venue << "\n";
        }
        file.close();
    }
}

// ==========================================
// SECTION 5: DISPLAY LOGIC
// ==========================================

// Displays slots table. Optional 'filterInstructor' only shows slots for that person.
void showAvailableSlots(string filterInstructor = "") {
    cout << "\n--- AVAILABLE SLOTS ---\n";
    cout << left << setw(5) << "ID" << setw(20) << "Instructor" 
         << setw(15) << "Date" << setw(10) << "Time" << setw(20) << "Venue" << endl;
    cout << "----------------------------------------------------------------------\n";

    bool found = false;
    for (const auto& slot : availableSlots) {
        if (filterInstructor == "" || slot.instructorName == filterInstructor) {
            cout << left << setw(5) << slot.id << setw(20) << slot.instructorName 
                 << setw(15) << slot.date << setw(10) << slot.time << setw(20) << slot.venue << endl;
            found = true;
        }
    }
    if (!found) cout << "   (No slots available)\n";
    cout << "----------------------------------------------------------------------\n";
}

void showBookings(string filterInstructor = "") {
    cout << "\n--- CONFIRMED APPOINTMENTS ---\n";
    cout << left << setw(5) << "ID" << setw(15) << "Student" << setw(25) << "Email" 
         << setw(15) << "Date" << setw(10) << "Time" << endl;
    cout << "--------------------------------------------------------------------------------\n";
    
    bool found = false;
    for (const auto& b : confirmedBookings) {
        if (filterInstructor == "" || b.instructorName == filterInstructor) {
            cout << left << setw(5) << b.id << setw(15) << b.studentName << setw(25) << b.studentEmail
                 << setw(15) << b.date << setw(10) << b.time << endl;
            found = true;
        }
    }
    if (!found) cout << "   (No bookings found)\n";
    cout << "--------------------------------------------------------------------------------\n";
}

// ==========================================
// SECTION 6: CORE FEATURES (CRUD)
// ==========================================

void deleteSlot(string instructorName) {
    showAvailableSlots(instructorName);
    int targetId;
    cout << "\nEnter Slot ID to DELETE: ";
    cin >> targetId;
    cin.ignore(); // Clear buffer for subsequent pauses

    bool found = false;
    // Iterator used here to safely erase from vector while looping
    for (auto it = availableSlots.begin(); it != availableSlots.end(); ++it) {
        if (it->id == targetId && it->instructorName == instructorName) {
            availableSlots.erase(it);
            saveAvailability();
            cout << "[SUCCESS] Availability removed.\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "[ERROR] ID not found or unauthorized.\n";
}

void editSlot(string instructorName) {
    showAvailableSlots(instructorName);
    int targetId;
    cout << "\nEnter Slot ID to EDIT: ";
    cin >> targetId;

    bool found = false;
    for (auto &slot : availableSlots) {
        if (slot.id == targetId && slot.instructorName == instructorName) {
            cout << "--- Editing Slot ID " << targetId << " ---\n";
            cout << "Current Date: " << slot.date << " | New Date: "; cin >> slot.date;
            cout << "Current Time: " << slot.time << " | New Time: "; cin >> slot.time;
            cin.ignore(); // Clear buffer before getline
            cout << "Current Venue: " << slot.venue << " | New Venue: "; getline(cin, slot.venue);
            
            saveAvailability();
            cout << "[SUCCESS] Slot updated.\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cin.ignore(); 
        cout << "[ERROR] ID not found or unauthorized.\n";
    }
}

void deleteBooking(string instructorName) {
    showBookings(instructorName);
    int targetId;
    cout << "\nEnter Booking ID to CANCEL/DELETE: ";
    cin >> targetId;
    cin.ignore();

    bool found = false;
    for (auto it = confirmedBookings.begin(); it != confirmedBookings.end(); ++it) {
        if (it->id == targetId && it->instructorName == instructorName) {
            confirmedBookings.erase(it);
            saveBookings();
            cout << "[SUCCESS] Booking cancelled and removed from database.\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "[ERROR] ID not found.\n";
}

void editBooking(string instructorName) {
    showBookings(instructorName);
    int targetId;
    cout << "\nEnter Booking ID to EDIT: ";
    cin >> targetId;

    bool found = false;
    for (auto &b : confirmedBookings) {
        if (b.id == targetId && b.instructorName == instructorName) {
            cout << "--- Editing Booking ID " << targetId << " (" << b.studentName << ") ---\n";
            cout << "Current Date: " << b.date << " | New Date: "; cin >> b.date;
            cout << "Current Time: " << b.time << " | New Time: "; cin >> b.time;
            cin.ignore();
            cout << "Current Venue: " << b.venue << " | New Venue: "; getline(cin, b.venue);
            
            saveBookings();
            cout << "[SUCCESS] Appointment details updated.\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cin.ignore();
        cout << "[ERROR] ID not found.\n";
    }
}

// ==========================================
// SECTION 7: MENUS
// ==========================================

void instructorMenu() {
    string inputName, officialName;
    
    clearScreen();
    cout << "\n--- INSTRUCTOR AUTHENTICATION ---\n";
    cout << "Enter your Full Name: ";
    getline(cin, inputName);

    officialName = validateInstructorName(inputName);

    if (officialName == "INVALID") {
        cout << "\n[ERROR] Name not recognized in our database.\n";
        cout << "Allowed Instructors:\n";
        for(const string& s : AUTHORIZED_INSTRUCTORS) cout << "- " << s << endl;
        pause();
        return; 
    }

    int choice;
    do {
        clearScreen();
        cout << "\n[" << officialName << "'s DASHBOARD]\n";
        cout << "1. Add New Availability\n";
        cout << "2. Edit an Available Slot\n";
        cout << "3. Delete an Available Slot\n";
        cout << "----------------------------\n";
        cout << "4. Edit a Student Booking\n";
        cout << "5. Delete a Student Booking\n";
        cout << "----------------------------\n";
        cout << "6. View My Available Slots\n";
        cout << "7. View My Student Bookings\n";
        cout << "8. Logout\nSelect: ";
        cin >> choice; cin.ignore();

        switch(choice) {
            case 1: {
                // Add Logic: Calculate new ID based on max existing ID to avoid duplicates
                AvailableSlot s;
                int maxId = 0;
                for(auto& sl : availableSlots) if(sl.id > maxId) maxId = sl.id;
                
                s.id = maxId + 1;
                s.instructorName = officialName;
                cout << "Date (YYYY-MM-DD): "; cin >> s.date;
                cout << "Time (HH:MM): "; cin >> s.time; cin.ignore();
                cout << "Venue: "; getline(cin, s.venue);
                
                availableSlots.push_back(s);
                saveAvailability();
                cout << "[SUCCESS] Availability Added.\n";
                pause();
                break;
            }
            case 2: editSlot(officialName); pause(); break;
            case 3: deleteSlot(officialName); pause(); break;
            case 4: editBooking(officialName); pause(); break;
            case 5: deleteBooking(officialName); pause(); break;
            case 6: showAvailableSlots(officialName); pause(); break;
            case 7: showBookings(officialName); pause(); break;
        }
    } while(choice != 8);
}

void studentMenu() {
    string name, email;
    clearScreen();
    cout << "\nStudent Name: ";
    getline(cin, name);

    int choice;
    do {
        clearScreen();
        cout << "\n[STUDENT PANEL]\n";
        cout << "1. View All Available Slots\n";
        cout << "2. Book a Slot\n";
        cout << "3. Back\nSelect: ";
        cin >> choice; cin.ignore();

        switch(choice) {
            case 1: showAvailableSlots(); pause(); break;
            case 2: {
                showAvailableSlots();
                int targetId;
                cout << "Enter ID to book: ";
                cin >> targetId;

                bool found = false;
                for (auto it = availableSlots.begin(); it != availableSlots.end(); ++it) {
                    if (it->id == targetId) {
                        cout << "To confirm booking, please enter your Email: ";
                        cin >> email;
                        cin.ignore(); 

                        // 1. Create new booking record
                        Booking b;
                        b.id = confirmedBookings.empty() ? 1 : confirmedBookings.back().id + 1;
                        b.studentName = name;
                        b.studentEmail = email;
                        b.instructorName = it->instructorName;
                        b.date = it->date;
                        b.time = it->time;
                        b.venue = it->venue;

                        // 2. Add to bookings and save
                        confirmedBookings.push_back(b);
                        saveBookings();

                        // 3. Remove from available slots and save
                        availableSlots.erase(it);
                        saveAvailability();

                        cout << "[SUCCESS] Appointment Confirmed!\n";
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    cin.ignore();
                    cout << "[ERROR] Invalid ID.\n";
                }
                pause();
                break;
            }
        }
    } while(choice != 3);
}

bool checkPassword() {
    string input;
    cout << "Enter Administrator Password: ";
    cin >> input;
    cin.ignore();
    
    if (input == INSTRUCTOR_PASSWORD) return true;
    cout << "\n[ACCESS DENIED]\n";
    pause();
    return false;
}

// ==========================================
// SECTION 8: MAIN EXECUTION
// ==========================================

int main() {
    // 1. Load data from files immediately on startup
    loadAvailability();
    loadBookings();

    int opt;
    do {
        clearScreen();
        cout << "\n=== CONSULTATION RESERVATION SYSTEM ===\n";
        cout << "1. Instructor Login\n";
        cout << "2. Student Login\n";
        cout << "3. Exit\n";
        cout << "Select: ";
        cin >> opt; cin.ignore();

        switch(opt) {
            case 1: 
                if (checkPassword()) instructorMenu();
                break;
            case 2: 
                studentMenu(); 
                break;
            case 3:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid Option.\n";
                pause();
        }

    } while(opt != 3);
    return 0;
}