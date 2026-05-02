#include "Q2_Submission.h"
#include <iostream>

using namespace std;

//Hammad Rehan
//i25-0816

int main() {
    // 1000MB Storage, 512MB RAM
    Computer Comp(1000, 512);
    int selection = -1;

    // C-style character arrays for input
    char appName[50];
    char key[50];
    char val[50];
    char fileName[50];
    char content[500];

    while (selection != 0) {
        cout << "\n================= FAST Computer System Simulation =================" << endl;
        cout << "1 Launch Application" << endl;
        cout << "2 Close Application" << endl;
        cout << "3 File Explorer Menu (Files/Recycle Bin)" << endl;
        cout << "4 Calculator Menu" << endl;
        cout << "5 Settings Menu" << endl;
        cout << "6 Display System Status" << endl;
        cout << "0 Shutdown" << endl;
        cout << "Enter Selection: ";
        cin >> selection;

        switch (selection) {
        case 1:
            cout << "Enter App Name (FileExplorer, Calculator, Settings, RecycleBin): ";
            cin >> appName;
            if (Comp.launchApp(appName)) {
                cout << "Successfully launched " << appName << endl;
            }
            else {
                cout << "Failed to launch.... check App Name or RAM" << endl;
            }
            break;

        case 2:
            cout << "Enter App Name to Close: ";
            cin >> appName;
            Comp -= appName; 
            break;

        case 3: {
            if (!Comp.getFileExplorer()->getRunning()) {
                cout << "Error: FileExplorer not running!!! " << endl;
                break;
            }
            int fChoice;
            cout << "\n================= File Explorer =================\n"
                 <<"1 Create File\n"
                 <<"2 List Files\n"
                 <<"3 Delete File\n"
                 <<"4 Restore from Bin\n"
                 <<"5 List Bin"
                 <<"\nChoice: ";
            cin >> fChoice;
            if (fChoice == 1) {
                int size;
                cout << "Name: "; 
                cin >> fileName;
                cout << "Size (MB): "; 
                cin >> size;
                cout << "Enter Conten (MAX 500 chars): ";
                cin >> content;
                Comp.createFile(fileName, content, size);
            }
            else if (fChoice == 2) Comp.listFiles();
            else if (fChoice == 3) {
                cout << "Name to delete: "; 
                cin >> fileName;
                Comp.deleteFile(fileName);
            }
            else if (fChoice == 4) {
                cout << "Name to restore: "; 
                cin >> fileName;
                Comp.restoreFile(fileName);
            }
            else if (fChoice == 5) Comp.listRecycleBin();
            break;
        }

        case 4: {
            if (!Comp.getCalculator()->getRunning()) {
                cout << "Error: Calculator must be running for this operation! " << endl;
                break;
            }
            double a, b;
            char op;
            cout << "Enter expression (e.g., 10 + 5): ";
            cin >> a >> op >> b;
            cout << "Result: " << Comp.calculate(a, op, b) << endl;

            char exp;
            cout << "Export history? (y/n): ";
            cin >> exp;
            if (exp == 'y')
                Comp.exportCalculations("history.txt");
            break;
        }

        case 5: {
            if (!Comp.getSettings()->getRunning()) {
                cout << "Errorr: ... setting must be running! " << endl;
                break;
            }
            cout <<"1 Set Setting\n"
                 <<"2 View Setting\n"
                 <<"Choice: ";

            int settingsChoice; cin >> settingsChoice;
            if (settingsChoice == 1) {
                cout << "Key: "; 
                cin >> key;
                cout << "Value: "; 
                cin >> val;
                Comp.setSetting(key, val);
            }
            else {
                cout << "Key: "; 
                cin >> key;
                const char* res = Comp.getSetting(key);
                if (res) cout << "Value: " << res << endl;
                else cout << "Not found." << endl;
            }
            break;
        }

        case 6:
           
            cout << Comp << endl;
            break;

        case 0:
            cout << "Shutting down..." << endl;
            break;

        default:
            cout << "Invalid selection." << endl;
        }
    }

    return 0;
}