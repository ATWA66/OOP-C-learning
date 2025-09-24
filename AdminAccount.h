#pragma once
#include "Account.h"
class AdminAccount : public Account {
public:
	AdminAccount(std::string password, std::string login);
	void changeUsrPass( Account& usr);
};