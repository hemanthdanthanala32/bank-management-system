#include "acc.h"
#include <stdio.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
unsigned long long ACCOUNT_NUMBERS[TOTAL_ACCOUNTS] = {0};
unsigned long ACCOUNT_BALANCES[TOTAL_ACCOUNTS] = {0};
unsigned int ACCOUNT_PINS[TOTAL_ACCOUNTS] = {0};
unsigned char ACCOUNT_NAMES[TOTAL_ACCOUNTS][50]= {0};
unsigned char DOB[TOTAL_ACCOUNTS][11]= {0};
unsigned long long MOBILE_NUMBERS[TOTAL_ACCOUNTS] = {0};
unsigned char ADDRESSES[TOTAL_ACCOUNTS][100]= {0};
time_t BLOCKED_TIME[TOTAL_ACCOUNTS]= {0};
time_t BLOCKED_TIME_PIN[TOTAL_ACCOUNTS]= {0};
int ACC_INDEX(unsigned long long ACCOUNT_NUMBER)
{
	for(int i=0; i<TOTAL_ACCOUNTS; i++)
	{
		if(ACCOUNT_NUMBER == ACCOUNT_NUMBERS[i])
			return i;
	}
	return -1;
}

int VERIFY_ACCOUNT(unsigned long long ACCOUNT_NUMBER, unsigned int ACCOUNT_PIN)
{
	for (int i = 0; i < TOTAL_ACCOUNTS; i++)
	{
		if (ACCOUNT_NUMBERS[i] == ACCOUNT_NUMBER)
		{
			if (ACCOUNT_PINS[i] == ACCOUNT_PIN)
				return i;
			else
				return -1;
		}
	}
	return -2;
}

int DOB_CHECK(const char DOB[])
{
	if (strlen(DOB) != 10) return 0;
	if (!isdigit(DOB[0]) || !isdigit(DOB[1]) ||
	        DOB[2] != '-' ||
	        !isdigit(DOB[3]) || !isdigit(DOB[4]) ||
	        DOB[5] != '-' ||
	        !isdigit(DOB[6]) || !isdigit(DOB[7]) ||
	        !isdigit(DOB[8]) || !isdigit(DOB[9]))
	{
		return 0;
	}
	int D = (DOB[0] - '0') * 10 + (DOB[1] - '0');
	int M = (DOB[3] - '0') * 10 + (DOB[4] - '0');
	int Y = (DOB[6] - '0') * 1000 + (DOB[7] - '0') * 100 +
	        (DOB[8] - '0') * 10 + (DOB[9] - '0');
	if (M < 1 || M > 12) return 0;
	if (D < 1) return 0;
	int max_day = 31;

	if (M == 2) {
		int leap = ( (Y % 4 == 0 && Y % 100 != 0) || (Y % 400 == 0) );
		max_day = leap ? 29 : 28;
	}
	else if (M == 4 || M == 6 || M == 9 || M == 11) {
		max_day = 30;
	}
	if (D > max_day) return 0;
	return 1;
}


unsigned long GET_ACCOUNT_BALANCE(int ACCOUNT_INDEX)
{
	return ACCOUNT_BALANCES[ACCOUNT_INDEX];
}
unsigned long WITHDRAW_AMOUNT(int ACCOUNT_INDEX, unsigned long AMOUNT)
{
	if (AMOUNT > ACCOUNT_BALANCES[ACCOUNT_INDEX])
		return ACCOUNT_BALANCES[ACCOUNT_INDEX];

	ACCOUNT_BALANCES[ACCOUNT_INDEX] -= AMOUNT;
	return ACCOUNT_BALANCES[ACCOUNT_INDEX];
}


unsigned long DEPOSIT_AMOUNT(int ACCOUNT_INDEX, unsigned long AMOUNT)
{
	ACCOUNT_BALANCES[ACCOUNT_INDEX] += AMOUNT;
	return ACCOUNT_BALANCES[ACCOUNT_INDEX];
}

void load_BALANCES()
{
	FILE *fp = fopen("balance.txt", "r");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			if (fscanf(fp, "%lu", &ACCOUNT_BALANCES[i]) != 1)
				ACCOUNT_BALANCES[i] = 0;
		}
		fclose(fp);
	}
	else
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			ACCOUNT_BALANCES[i] = 0;
	}
}

void save_BALANCES()
{
	FILE *fp = fopen("balance.txt", "w");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			fprintf(fp, "%lu\n", ACCOUNT_BALANCES[i]);
		fclose(fp);
	}
}

void load_pins()
{
	FILE *fp = fopen("pin.txt", "r");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			if (fscanf(fp, "%u", &ACCOUNT_PINS[i]) != 1)
				ACCOUNT_PINS[i] = 0;
		}
		fclose(fp);
	}
}

void save_pins()
{
	FILE *fp = fopen("pin.txt", "w");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			fprintf(fp, "%u\n", ACCOUNT_PINS[i]);
		fclose(fp);
	}
}
void load_ACCOUNT_NUMBERS()
{
	FILE *fp = fopen("acc_no.txt", "r");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			if (fscanf(fp, "%llu", &ACCOUNT_NUMBERS[i]) != 1)
				ACCOUNT_NUMBERS[i] = 0;
		}
		fclose(fp);
	}
}

void save_ACCOUNT_NUMBERS()
{
	FILE *fp = fopen("acc_no.txt", "w");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			fprintf(fp, "%llu\n", ACCOUNT_NUMBERS[i]);
		fclose(fp);
	}
}

void load_NAMES()
{
	FILE *fp=fopen("names.txt","r");
	if(fp!=NULL)
	{
		for(int i=0; i<TOTAL_ACCOUNTS; i++)
		{
			if(fgets(ACCOUNT_NAMES[i],50,fp)==NULL)
			{
				strcpy(ACCOUNT_NAMES[i],"");
			}
			ACCOUNT_NAMES[i][strcspn(ACCOUNT_NAMES[i],"\n")]='\0';
		}
		fclose(fp);
	}
}
void save_NAMES()
{
	FILE *fp=fopen("names.txt","w");
	if(fp!=NULL)
	{
		for(int i=0; i<TOTAL_ACCOUNTS; i++)
		{
			fprintf(fp,"%s\n",ACCOUNT_NAMES[i]);
		}
		fclose(fp);
	}
}
void load_DOB()
{
	FILE *fp = fopen("dob.txt", "r");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			if (fgets(DOB[i], 20, fp) == NULL)
			{
				strcpy(DOB[i], "");
			}
			DOB[i][strcspn(DOB[i], "\n")] = '\0';
		}
		fclose(fp);
	}
}

void save_DOB()
{
	FILE *fp = fopen("dob.txt", "w");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			fprintf(fp, "%s\n", DOB[i]);
		fclose(fp);
	}
}

void load_MOB()
{
	FILE* fp=fopen("mobile_no.txt","r");
	if(fp!=NULL)
	{
		for(int i=0; i<TOTAL_ACCOUNTS; i++)
		{
			if(fscanf(fp,"%llu",&MOBILE_NUMBERS[i])!=1)
				MOBILE_NUMBERS[i]=0;
		}
		fclose(fp);
	}
}
void save_MOB()
{
	FILE* fp=fopen("mobile_no.txt","w");
	if(fp!=NULL)
	{

		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			fprintf(fp, "%llu\n", MOBILE_NUMBERS[i]);
		fclose(fp);
	}
}
void load_ADD()
{
	FILE* fp=fopen("add.txt","r");
	if(fp!=NULL)
	{
		for(int i=0; i<TOTAL_ACCOUNTS; i++)
		{
			if(fgets(ADDRESSES[i],100,fp)==NULL)
				strcpy(ADDRESSES[i],"");
			ADDRESSES[i][strcspn(ADDRESSES[i],"\n")]='\0';
		}
		fclose(fp);
	}
}
void save_ADD()
{
	FILE* fp=fopen("add.txt","w");
	if(fp!=NULL)
	{
		for(int i=0; i<TOTAL_ACCOUNTS; i++)
		{
			fprintf(fp,"%s\n",ADDRESSES[i]);
		}
		fclose(fp);
	}
}
long long load_BLOCKED_TIME()
{
	FILE *fp = fopen("acc_blocked_t.txt", "r");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			long long temp;
			if (fscanf(fp, "%lld", &temp) == 1)
				BLOCKED_TIME[i] = (time_t) temp;
			else
				BLOCKED_TIME[i] = 0;
		}
		fclose(fp);
	}
	else
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			BLOCKED_TIME[i] = 0;
	}
}
long long save_BLOCKED_TIME()
{
	FILE *fp = fopen("acc_blocked_t.txt", "w");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			fprintf(fp, "%lld\n", (long long)BLOCKED_TIME[i]);
		}
		fclose(fp);
	}
}
long long load_BLOCKED_TIME_PIN()
{
	FILE *fp = fopen("acc_blocked_pin_t.txt", "r");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			long long temp;
			if (fscanf(fp, "%lld", &temp) == 1)
				BLOCKED_TIME_PIN[i] = (time_t) temp;
			else
				BLOCKED_TIME_PIN[i] = 0;
		}
		fclose(fp);
	}
	else
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
			BLOCKED_TIME_PIN[i] = 0;
	}
}
long long save_BLOCKED_TIME_PIN()
{
	FILE *fp = fopen("acc_blocked_pin_t.txt", "w");
	if (fp != NULL)
	{
		for (int i = 0; i < TOTAL_ACCOUNTS; i++)
		{
			fprintf(fp, "%lld\n", (long long)BLOCKED_TIME_PIN[i]);
		}
		fclose(fp);
	}
}
void load_ALL()
{
	load_ACCOUNT_NUMBERS();
	load_NAMES();
	load_DOB();
	load_ADD();
	load_MOB();
	load_pins();
	load_BALANCES();
}
