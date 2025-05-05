//
// This file contains member functions definitions for the PasswordProxy class
//

#include "./mockos/PasswordProxy.h"
#include <iostream>
#include <string>
using namespace std;

PasswordProxy::PasswordProxy(AbstractFile * pointer, std::string password) :file_pointer(pointer), password(password){
}

//prompt the user for a password
std::string PasswordProxy::passwordPrompt() {
    cout<<"Enter password: "<<endl;
    std::string answer;
    cin>> answer;
    std::cin.ignore();
    return answer;
}

bool PasswordProxy::checkPassword(std::string check_password) {
    if (check_password==password) {
        cout<<"Password Correct!"<<endl;
        return true;
    }
    cout<<"Password Incorrect!"<<endl;
    return false;
}

//check the password and then execute read(), write() and append() similar to the non password protected file
std::vector<char> PasswordProxy::read() {
    std::string password = PasswordProxy::passwordPrompt();
    if (checkPassword(password)) {
        return file_pointer->read();
    }
    return std::vector<char>();
}
int PasswordProxy::write(std::vector<char> file) {
    std::string password = PasswordProxy::passwordPrompt();
    if (checkPassword(password)) {
        return file_pointer->write(file);
    }
    return 1;
}
int PasswordProxy::append(std::vector<char> file) {
    std::string password = PasswordProxy::passwordPrompt();
    if (checkPassword(password)) {
        return file_pointer->append(file);
    }
    return 1;
}

unsigned int PasswordProxy::getSize() {
    return file_pointer->getSize();

}
std::string PasswordProxy::getName() {
    return file_pointer->getName();
}

//accept the visitor to the proxy if the password is correct
void PasswordProxy::accept(AbstractFileVisitor * visitor) {
    std::string password = PasswordProxy::passwordPrompt();
    if (checkPassword(password)) {
        return file_pointer->accept(visitor);
    }
}

PasswordProxy::~PasswordProxy() {
    delete file_pointer;
}

//clone the passwordproxy
AbstractFile* PasswordProxy:: clone(std::string name) {
        AbstractFile * clone=file_pointer->clone(name);
        PasswordProxy * newproxy=new PasswordProxy(clone, password);
        return newproxy;
};