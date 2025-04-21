#include "./mockos/PasswordProxy.h"

#include <iostream>
#include <string>
using namespace std;

PasswordProxy::PasswordProxy(AbstractFile * pointer, std::string password) :file_pointer(pointer), password(password){
}

std::string PasswordProxy::passwordPrompt() {
    cout<<"Enter password: "<<endl;
    std::string answer;
    cin>> answer;
    return answer;
}

bool PasswordProxy::checkPassword(std::string check_password) {
    if (check_password==password) {
        return true;
    }
    return false;
}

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
void PasswordProxy::accept(AbstractFileVisitor * visitor) {
    std::string password = PasswordProxy::passwordPrompt();
    if (checkPassword(password)) {
        return file_pointer->accept(visitor);
    }
}

PasswordProxy::~PasswordProxy() {
    delete file_pointer;
}

AbstractFile* PasswordProxy:: clone(std::string name) {
    if (this->checkPassword(this->passwordPrompt())) {
        AbstractFile * clone=file_pointer->clone(name);
        PasswordProxy * newproxy=new PasswordProxy(clone, this->passwordPrompt());
        return newproxy;
    }
    else {
        return nullptr;
    }
};