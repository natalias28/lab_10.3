#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;


enum RoomType { SINGLE, DOUBLE };
string roomTypeStr[] = { "Single", "Double" };


struct Resident {
    string surname;
    string initials;
    int roomNumber;
    RoomType type;
    union {
        double extra_fee;    
        int roommate_count;  
    };
};


void AddResident(Resident*& p, int& N);
void RemoveResident(Resident*& p, int& N);
void EditResident(Resident* p, const int N);
void Print(Resident* p, const int N);
void Search(Resident* p, const int N);
void SaveToFile(Resident* p, const int N, const char* filename);
void LoadFromFile(Resident*& p, int& N, const char* filename);

int main() {
    int N = 0;
    Resident* p = nullptr;
    char filename[100];
    int menuItem;

    do {
        cout << "\n\nSelect an action:\n\n";
        cout << " [1] - Add a resident\n";
        cout << " [2] - Remove a resident\n";
        cout << " [3] - Edit resident data\n";
        cout << " [4] - Display the list of residents\n";
        cout << " [5] - Find room by resident's surname\n";
        cout << " [6] - Save data to file\n";
        cout << " [7] - Load data from file\n\n";
        cout << " [0] - Exit program\n\n";
        cout << "Enter value: ";
        cin >> menuItem;
        cout << endl;

        switch (menuItem) {
        case 1:
            AddResident(p, N);
            break;
        case 2:
            RemoveResident(p, N);
            break;
        case 3:
            EditResident(p, N);
            break;
        case 4:
            Print(p, N);
            break;
        case 5:
            Search(p, N);
            break;
        case 6:
            cin.get(); cin.sync(); 
            cout << "Enter filename: "; cin.getline(filename, 99);
            SaveToFile(p, N, filename);
            break;
        case 7:
            cin.get(); cin.sync();
            cout << "Enter filename: "; cin.getline(filename, 99);
            LoadFromFile(p, N, filename);
            break;
        case 0:
            break;
        default:
            cout << "Invalid input! Please enter a valid menu number." << endl;
        }
    } while (menuItem != 0);

    delete[] p; 
    return 0;
}

void AddResident(Resident*& p, int& N) {
    Resident* tmp = new Resident[N + 1];
    for (int i = 0; i < N; i++) {
        tmp[i] = p[i];
    }

    cout << "Enter new resident data:" << endl;
    cin.get(); cin.sync();
    cout << " Surname: "; getline(cin, tmp[N].surname);
    cout << " Initials: "; getline(cin, tmp[N].initials);
    cout << " Room number (1-15): "; cin >> tmp[N].roomNumber;

    while (tmp[N].roomNumber < 1 || tmp[N].roomNumber > 15) {
        cout << " Error! The hotel has 15 rooms. Enter a valid number (1-15): ";
        cin >> tmp[N].roomNumber;
    }

    
    if (tmp[N].roomNumber <= 5) {
        tmp[N].type = SINGLE;
        cout << " Extra fee for single room: ";
        cin >> tmp[N].extra_fee;
    }
    else {
        tmp[N].type = DOUBLE;
        cout << " Number of roommates: ";
        cin >> tmp[N].roommate_count;
    }

    delete[] p;
    p = tmp;
    N++;
    cout << "Resident successfully added." << endl;
}

void RemoveResident(Resident*& p, int& N) {
    if (N == 0) {
        cout << "The list is empty!" << endl;
        return;
    }
    int index;
    cout << "Enter the ID number to remove (1-" << N << "): ";
    cin >> index;

    if (index < 1 || index > N) {
        cout << "Invalid number!" << endl;
        return;
    }

    index--; 
    Resident* tmp = new Resident[N - 1];
    for (int i = 0, j = 0; i < N; i++) {
        if (i != index) {
            tmp[j++] = p[i];
        }
    }

    delete[] p;
    p = tmp;
    N--;
    cout << "Data removed successfully." << endl;
}

void EditResident(Resident* p, const int N) {
    if (N == 0) {
        cout << "The list is empty!" << endl;
        return;
    }
    int index;
    cout << "Enter the ID number to edit (1-" << N << "): ";
    cin >> index;

    if (index < 1 || index > N) {
        cout << "Invalid number!" << endl;
        return;
    }

    index--;
    cin.get(); cin.sync();
    cout << " Surname: "; getline(cin, p[index].surname);
    cout << " Initials: "; getline(cin, p[index].initials);
    cout << " Room number (1-15): "; cin >> p[index].roomNumber;

    while (p[index].roomNumber < 1 || p[index].roomNumber > 15) {
        cout << " Error! Enter a valid number (1-15): ";
        cin >> p[index].roomNumber;
    }

    if (p[index].roomNumber <= 5) {
        p[index].type = SINGLE;
        cout << " Extra fee for single room: ";
        cin >> p[index].extra_fee;
    }
    else {
        p[index].type = DOUBLE;
        cout << " Number of roommates: ";
        cin >> p[index].roommate_count;
    }
    cout << "Data updated successfully." << endl;
}

void Print(Resident* p, const int N) {
    if (N == 0) {
        cout << "The list is empty." << endl;
        return;
    }
    cout << "==========================================================================" << endl;
    cout << " ID | Surname        | Initials | Room    | Type       | Fee     | Mates |" << endl;
    cout << "--------------------------------------------------------------------------" << endl;
    for (int i = 0; i < N; i++) {
        cout << " " << setw(2) << right << i + 1 << " | "
            << setw(14) << left << p[i].surname << " | "
            << setw(8) << left << p[i].initials << " | "
            << setw(7) << right << p[i].roomNumber << " | ";

        if (p[i].type == SINGLE) {
            cout << setw(10) << left << roomTypeStr[p[i].type] << " | "
                << setw(7) << setprecision(2) << fixed << right << p[i].extra_fee << " | "
                << setw(5) << right << "-" << " |" << endl;
        }
        else {
            cout << setw(10) << left << roomTypeStr[p[i].type] << " | "
                << setw(7) << right << "-" << " | "
                << setw(5) << right << p[i].roommate_count << " |" << endl;
        }
    }
    cout << "==========================================================================" << endl;
}

void Search(Resident* p, const int N) {
    if (N == 0) {
        cout << "The list is empty!" << endl;
        return;
    }
    cin.get(); cin.sync();
    string searchSurname;
    cout << "Enter the resident's surname: ";
    getline(cin, searchSurname);

    int count = 0;
    int lastFoundIndex = -1;

    
    for (int i = 0; i < N; i++) {
        if (p[i].surname == searchSurname) {
            count++;
            lastFoundIndex = i;
        }
    }

    if (count == 0) {
        cout << "No resident found with this surname." << endl;
    }
    else if (count == 1) {
        cout << "Resident " << p[lastFoundIndex].surname << " " << p[lastFoundIndex].initials
            << " lives in room: " << p[lastFoundIndex].roomNumber << endl;
    }
    else {
        string searchInitials;
        cout << "There are several residents with this surname." << endl;
        cout << "Enter initials: ";
        getline(cin, searchInitials);

        bool found = false;
        for (int i = 0; i < N; i++) {
            if (p[i].surname == searchSurname && p[i].initials == searchInitials) {
                cout << "Resident " << p[i].surname << " " << p[i].initials
                    << " lives in room: " << p[i].roomNumber << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "No resident found with this exact surname and initials." << endl;
        }
    }
}

void SaveToFile(Resident* p, const int N, const char* filename) {
    ofstream fout(filename, ios::binary); 
    fout.write((char*)&N, sizeof(N));     

    for (int i = 0; i < N; i++) {
        fout.write((char*)&p[i], sizeof(Resident)); 
    }
    fout.close(); 
    cout << "Data successfully saved to file." << endl;
}

void LoadFromFile(Resident*& p, int& N, const char* filename) {
    ifstream fin(filename, ios::binary); 

    if (!fin.is_open()) {
        cout << "Error opening file!" << endl;
        return;
    }

    delete[] p; 
    fin.read((char*)&N, sizeof(N)); 

    p = new Resident[N]; 

    for (int i = 0; i < N; i++) {
        fin.read((char*)&p[i], sizeof(Resident)); 
    }
    fin.close(); 
    cout << "Data successfully loaded from file." << endl;
}