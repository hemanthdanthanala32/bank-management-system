#ifndef ACC_H
#define ACC_H
#define TOTAL_ACCOUNTS 100
#include<time.h>
int VERIFY_ACCOUNT(unsigned long long ACCOUNT_NUMBER, unsigned int ACCOUNT_PIN);
unsigned long GET_ACCOUNT_BALANCE(int ACCOUNT_INDEX);
unsigned long WITHDRAW_AMOUNT(int ACCOUNT_INDEX, unsigned long AMOUNT);
unsigned long DEPOSIT_AMOUNT(int ACCOUNT_INDEX, unsigned long AMOUNT);
int ACC_INDEX(unsigned long long ACCOUNT_NUMBER);
int DOB_CHECK(const char DOB[]);
extern unsigned int ACCOUNT_PINS[];
extern unsigned long ACCOUNT_BALANCES[];
extern unsigned long long ACCOUNT_NUMBERS[];
extern unsigned long long MOBILE_NUMBERS[TOTAL_ACCOUNTS];
extern unsigned long long ACCOUNT_NUMBER_CREATION();
extern unsigned char ACCOUNT_NAMES[TOTAL_ACCOUNTS][50];
extern unsigned char DOB[TOTAL_ACCOUNTS][11];
extern unsigned char ADDRESSES[TOTAL_ACCOUNTS][100];
extern time_t BLOCKED_TIME[TOTAL_ACCOUNTS];
extern time_t BLOCKED_TIME_PIN[TOTAL_ACCOUNTS];
extern int new_index;
extern int DOB_CHECK(const char DOB[]);
void load_pins();
void save_pins();
void load_BALANCES();
void save_BALANCES();
void load_ACCOUNT_NUMBERS();
void save_ACCOUNT_NUMBERS();
void load_NAMES();
void save_NAMES();
void load_ALL();
void load_DOB();
void save_DOB();
void load_MOB();
void save_MOB();
void load_ADD();
void save_ADD();
long long load_BLOCKED_TIME();
long long save_BLOCKED_TIME();
long long load_BLOCKED_TIME_PIN();
long long save_BLOCKED_TIME_PIN();
#endif
