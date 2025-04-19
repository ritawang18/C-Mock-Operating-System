#include "mockos/LSCommand.h"
#include <iomanip>

using namespace std;

int LSCommand::execute(std::string input) {
    if (input == "") {
        auto file_set = system->getFileNames();
        int counter = 0;
        for (auto file : file_set) {
            cout<<setw(21)<<left<<file<<endl;
            if (counter % 2 == 0 && counter != 0) {
                cout<<endl;
            }
            counter++;
        }
    }
    else if (input == "-m") {

        auto file_set = system->getFileNames();
        for (auto file_name : file_set) {
            systemfiles[file_name]
            cout<<file<< <<endl;
            cout<<endl;
        }
    }
    else {
        cout<<"Invalid Command Input"<<endl;
        return -1;
    }
}