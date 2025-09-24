#include "AdminAccount.h"
#include "Account.h"
#include <iostream>
AdminAccount::AdminAccount(std::string password, std::string login)
	: Account(password, login) {
}
void AdminAccount::changeUsrPass(Account& usr) {
	usr.changePass(*this);
}
