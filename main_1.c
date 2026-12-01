#include <stdio.h>
#include<stdlib.h>
#include <string.h>
#include <time.h>
#include<ctype.h>
#include "acc.h"
int main() {
	unsigned long long accountNumber, mobileNumber;
	int accountPin, mainOption, subOption, accountIndex, continueFlag = 1, remainingAttempts = 3,f=1;
	unsigned long transactionAmount;
	char inputBuffer[50];
	int c,proceed;
	load_ALL();
	do {
		int validMainOption = 0;


		while (!validMainOption) {
			printf("\nPRESS 1 TO CREATE AN ACCOUNT!\n");
			printf("PRESS 2 LOGGING INTO EXISTING BANK ACCOUNT\n");
			printf("PRESS 3 TO EXIT!\n");
			printf("ENTER OPTION: ");
			fgets(inputBuffer, sizeof(inputBuffer), stdin);
			inputBuffer[strcspn(inputBuffer, "\n")] = '\0';
			int invalidIndex = -1;
			char invalidChars[50];
			invalidChars[0] = '\0';
			for (int i = 0; i < (int)strlen(inputBuffer); i++) {
				if (inputBuffer[i] < '0' || inputBuffer[i] > '9') {
					invalidChars[++invalidIndex] = inputBuffer[i];
				}
			}
			invalidChars[invalidIndex + 1] = '\0';

			if (strlen(invalidChars) > 0) {
				printf("INVALID CHARACTERS ENTERED: ");
				for (int i = 0; i <= invalidIndex; i++)
					printf("'%c' ", invalidChars[i]);
				printf("\nPLEASE ENTER NUMERIC OPTION!\n");
				continue;
			}

			mainOption = 0;
			for (int i = 0; i < (int)strlen(inputBuffer); i++)
				mainOption = mainOption * 10 + (inputBuffer[i] - '0');

			if (mainOption < 1 || mainOption > 3) {
				printf("\nPLEASE ENTER VALID OPTION!\n");
				continue;
			}

			validMainOption = 1;
		}

		switch (mainOption) {
		case 1: {
			int proceedChoice;
			do {
				printf("\nHII THIS IS ACCOUNT BOT\n");
				printf("IN ORDER TO CREATE AN ACCOUNT ACCORDING TO OUR BANK'S CRITERIA\n");
				printf("WE TAKE DETAILS OF CUSTOMER SUCH AS:\n");
				printf("1) NAME\n2) DATE OF BIRTH\n3) ADDRESS\n4) MOBILE NUMBER\n");
				printf("IF YOU AGREE TO PROCEED WITH THE DETAILS LISTED ABOVE\n");
				printf("PRESS 1 TO PROCEED\nPRESS 2 TO EXIT\n");


				fgets(inputBuffer, sizeof(inputBuffer), stdin);
				inputBuffer[strcspn(inputBuffer, "\n")] = '\0';


				int invalidIndex = -1;
				char invalidChars[50];
				invalidChars[0] = '\0';
				for (int i = 0; i < (int)strlen(inputBuffer); i++) {
					if (inputBuffer[i] != '1' && inputBuffer[i] != '2') {
						invalidChars[++invalidIndex] = inputBuffer[i];
					}
				}
				invalidChars[invalidIndex + 1] = '\0';

				if (strlen(invalidChars) > 0 || (inputBuffer[0] != '1' && inputBuffer[0] != '2')) {
					printf("INVALID ENTRY! ENTER 1 OR 2 ONLY, INVALID CHARACTERS: ");
					for (int i = 0; i <= invalidIndex; i++) printf("'%c' ", invalidChars[i]);
					printf("\n");
					continue;
				}

				proceedChoice = inputBuffer[0] - '0';
				if (proceedChoice == 2)
				{	printf("\nTHANK YOU\n      VISIT AGAIN\n");
					return 0;
				}
			} while (proceedChoice != 1);


			int newIndex = -1;
			for (unsigned long long i = 0; i < TOTAL_ACCOUNTS; i++) {
				if (ACCOUNT_NUMBERS[i] == 0) {
					newIndex = i;
					break;
				}
			}
			if (newIndex == -1) {
				printf("NO AVAILABLE ACCOUNT SLOTS.\n");
				return 0;
			}

			if (newIndex == 0)
				ACCOUNT_NUMBERS[newIndex] = 100000000000ULL;
			else
				ACCOUNT_NUMBERS[newIndex] = ACCOUNT_NUMBERS[newIndex - 1] + 1;



			char invalidChars[50];
			int invalidIndex;
			printf("ENTER YOUR NAME:\n");

			do {

				invalidIndex = 0;
				invalidChars[0] = '\0';

				scanf(" %[^\n]", inputBuffer);

				for (int i = 0; inputBuffer[i] != '\0'; i++) {


					if (!isalpha((unsigned char)inputBuffer[i])&&inputBuffer[i]!=' ')
					{
						invalidChars[invalidIndex++] = inputBuffer[i];
						invalidChars[invalidIndex] = '\0';
					}
				}

				if (invalidIndex > 0) {
					printf("YOU HAVE ENTERED INVALID CHARACTERS: ");
					for (int i = 0; i < invalidIndex; i++) {
						printf("'%c' ", invalidChars[i]);
					}
					printf("\nENTER AGAIN:\n");
				}

			} while (invalidIndex != 0);
			strcpy(ACCOUNT_NAMES[newIndex],inputBuffer);

			save_NAMES();


			save_ACCOUNT_NUMBERS();
			printf("HII! %s\nENTER DATE OF BIRTH (DD-MM-YYYY): ", ACCOUNT_NAMES[newIndex]);
			while (1) {
				scanf(" %[^\n]", inputBuffer);
				while ((c = getchar()) != '\n' && c != EOF) {}

				int valid = 1;
				if (strlen(inputBuffer) != 10)
					valid = 0;
				int invalidIndex = -1;
				char invalidChars[50];
				for (int i = 0; i < strlen(inputBuffer); i++) {
					if (i == 2 || i == 5) {
						if (inputBuffer[i] != '-') invalidChars[++invalidIndex] = inputBuffer[i];
					} else if (inputBuffer[i] < '0' || inputBuffer[i] > '9') {
						invalidChars[++invalidIndex] = inputBuffer[i];
					}
				}

				if (invalidIndex >= 0) {
					printf("%s YOU HAVE ENTERED INVALID CHARACTERS: ", ACCOUNT_NAMES[newIndex]);
					for (int i = 0; i <= invalidIndex; i++) printf("'%c' ", invalidChars[i]);
					printf("\nKINDLY ENTER YOUR VALID DATE OF BIRTH AS DD-MM-YYYY!\n");
					continue;
				}
				if (!DOB_CHECK(inputBuffer)) {
					printf("%s IT SEEMS YOU MAY ENTERED INVALID DOB ONCE RECHECK THE D/M/Y AND ENTER AGAIN!\n", ACCOUNT_NAMES[newIndex]);
					continue;
				}
				strcpy(DOB[newIndex],inputBuffer);
				save_DOB();
				break;
			}

			printf("ENTER YOUR ADDRESS: ");

			scanf(" %[^\n]", ADDRESSES[newIndex]);
			save_ADD();

			while (1) {
				printf("ENTER YOUR MOBILE NUMBER: ");
				while ((c = getchar()) != '\n' && c != EOF) {}
				scanf("%49s", inputBuffer);

				int invalidIndex = -1;
				char invalidChars[50];
				invalidChars[0] = '\0';
				for (int i = 0; i < (int)strlen(inputBuffer); i++)
					if (inputBuffer[i] < '0' || inputBuffer[i] > '9') invalidChars[++invalidIndex] = inputBuffer[i];
				invalidChars[invalidIndex + 1] = '\0';

				if (strlen(invalidChars) > 0) {
					printf("INVALID CHARACTERS: \n");
					for (int i = 0; i <= invalidIndex; i++) printf("'%c' ", invalidChars[i]);
					printf("\n%s MOBILE NUMBER MUST BE 10 DIGITS!\n", ACCOUNT_NAMES[newIndex]);
					continue;
				}

				if (strlen(inputBuffer) != 10) {
					printf("\n %s ENTER 10 DIGITS ONLY!\n", ACCOUNT_NAMES[newIndex]);
					continue;
				}

				mobileNumber = 0;
				for (int i = 0; i < 10; i++) mobileNumber = mobileNumber * 10 + (inputBuffer[i] - '0');
				break;
			}
			MOBILE_NUMBERS[newIndex] = mobileNumber;
			save_MOB();

			accountPin = (DOB[newIndex][6] - '0') * 1000 +
			             (DOB[newIndex][7] - '0') * 100 +
			             (DOB[newIndex][8] - '0') * 10 +
			             (DOB[newIndex][9] - '0');
			ACCOUNT_PINS[newIndex] = accountPin;
			save_pins();

			while (1) {
				printf("DEPOSIT MINIMUM 500 AND MULTIPLES OF 100/500: ");
				while ((c = getchar()) != '\n' && c != EOF) {}
				scanf("%49s", inputBuffer);

				int invalidIndex = -1;
				char invalidChars[50];
				invalidChars[0] = '\0';
				for (int i = 0; i < (int)strlen(inputBuffer); i++)
					if (inputBuffer[i] < '0' || inputBuffer[i] > '9') invalidChars[++invalidIndex] = inputBuffer[i];
				invalidChars[invalidIndex + 1] = '\0';

				if (strlen(invalidChars) > 0) {
					printf("INVALID CHARACTERS: ");
					for (int i = 0; i <= invalidIndex; i++) printf("'%c' ", invalidChars[i]);
					printf("\n%s ENTER NUMERIC AMOUNT ONLY!\n", ACCOUNT_NAMES[newIndex]);
					continue;
				}

				transactionAmount = 0;
				for (int i = 0; i < (int)strlen(inputBuffer); i++)
					transactionAmount = transactionAmount * 10 + (inputBuffer[i] - '0');

				if (transactionAmount < 500) {
					printf("%s ACCORDING TO OUR BANK'S CRITERIA MINIMUM 500 SHOULD BE DEPOSITED!\n", ACCOUNT_NAMES[newIndex]);
					continue;
				}
				if (transactionAmount % 100 != 0 && transactionAmount % 500 != 0) {
					printf("AMOUINT SHOULD BE ONLY MULTIPLES OF 100/500 !\n");
					continue;
				}
				break;
			}
			DEPOSIT_AMOUNT(newIndex, transactionAmount);
			save_BALANCES();

			printf("\nWELCOME %s! ACCOUNT CREATED!\nACCOUNT NUMBER: %llu\nMOBILE NUMBER : %llu\nDOB           : %s\nADDRESS       : %s\n        \nTHANK YOU\n      VISIT AGAIN\n",
			       ACCOUNT_NAMES[newIndex], ACCOUNT_NUMBERS[newIndex], MOBILE_NUMBERS[newIndex], DOB[newIndex], ADDRESSES[newIndex]);

			return 0;
		}

		case 2: {
			load_BLOCKED_TIME();

			while (1) {
				printf("ENTER 12-DIGITED ACCOUNT NUMBER: ");
				fgets(inputBuffer, sizeof(inputBuffer), stdin);

				int len = strlen(inputBuffer);
				if (len > 0 && (inputBuffer[len - 1] == '\n' || inputBuffer[len - 1] == '\r'))
					inputBuffer[len - 1] = '\0';
				if (len > 1 && inputBuffer[len - 2] == '\r')
					inputBuffer[len - 2] = '\0';


				int startIndex = 0;
				while (inputBuffer[startIndex] == ' ' && inputBuffer[startIndex] != '\0') startIndex++;


				int endIndex = strlen(inputBuffer) - 1;
				while (endIndex >= 0 && inputBuffer[endIndex] == ' ') {
					inputBuffer[endIndex] = '\0';
					endIndex--;
				}


				int invalidIndex = 0;
				char invalidChars[50] = "";
				for (int i = startIndex; i <= endIndex; i++) {
					if (inputBuffer[i] < '0' || inputBuffer[i] > '9') {
						invalidChars[invalidIndex++] = inputBuffer[i];
					}
				}
				invalidChars[invalidIndex] = '\0';

				if (invalidIndex > 0) {
					printf("INVALID CHARACTERS: ");
					for (int i = 0; i < invalidIndex; i++) printf("'%c' ", invalidChars[i]);
					printf("\n");
					continue;
				}

				if ((endIndex - startIndex + 1) != 12) {
					printf("ENTER 12 DIGITS ONLY!\n");
					continue;
				}

				accountNumber = 0;
				for (int i = startIndex; i <= endIndex; i++)
					accountNumber = accountNumber * 10 + (inputBuffer[i] - '0');

				accountIndex = ACC_INDEX(accountNumber);
				if (accountIndex < 0) {
					printf("ACCOUNT NOT FOUND!\n");
					continue;
				}

				time_t CURRENT = time(NULL);
				if (CURRENT - BLOCKED_TIME[accountIndex] < 45) {
					printf("HI %s ACCOUNT IS TEMPORARILY BLOCKED, TRY AFTER %ld SECONDS\n",
					       ACCOUNT_NAMES[accountIndex],
					       45 - (CURRENT - BLOCKED_TIME[accountIndex]));
					goto EXIT;
				}

				break;


			}
			if (accountIndex < 0)
				break;
			remainingAttempts = 3;
			while (remainingAttempts > 0) {
				printf("%s ENTER PIN (4 DIGITS / YOB IF NEW USER): ", ACCOUNT_NAMES[accountIndex]);

				fgets(inputBuffer, sizeof(inputBuffer), stdin);


				int len = strlen(inputBuffer);
				if(len > 0 && (inputBuffer[len-1]=='\n' || inputBuffer[len-1]=='\r')) inputBuffer[len-1]='\0';
				if(len > 1 && inputBuffer[len-2]=='\r') inputBuffer[len-2]='\0';


				int start=0, end=strlen(inputBuffer)-1;
				while(inputBuffer[start]==' ' && start<=end) start++;
				while(end>=0 && inputBuffer[end]==' ') {
					inputBuffer[end]='\0';
					end--;
				}


				if(end-start+1 != 4) {
					printf("PIN MUST BE 4 DIGITS!\n");
					remainingAttempts--;
					if(remainingAttempts==0) {
						BLOCKED_TIME[accountIndex] = time(NULL);
						save_BLOCKED_TIME();
						printf("%s ACCOUNT IS BLOCKED FOR 45 SECONDS\n",ACCOUNT_NAMES[accountIndex]);
						goto EXIT;
						break;
					}
					printf("%d ATTEMPT(S) LEFT\n", remainingAttempts);
					continue;
				}

				int valid=1;
				for(int i=start; i<=end; i++)
					if(inputBuffer[i]<'0'||inputBuffer[i]>'9') valid=0;
				if(!valid) {
					printf("PIN MUST BE NUMERIC!\n");
					remainingAttempts--;
					if(remainingAttempts==0) {
						BLOCKED_TIME[accountIndex] = time(NULL);
						save_BLOCKED_TIME();
						printf("%s ACCOUNT IS BLOCKED FOR 45 SECONDS\n",ACCOUNT_NAMES[accountIndex]);
						continueFlag = 0;
						break;

					}
					printf("%d ATTEMPT(S) LEFT\n", remainingAttempts);
					continue;
				}

				accountPin = 0;
				for(int i=start; i<=end; i++)
					accountPin = accountPin*10 + (inputBuffer[i]-'0');
				if(accountPin != ACCOUNT_PINS[accountIndex]) {
					remainingAttempts--;
					if(remainingAttempts==0) {
						BLOCKED_TIME[accountIndex] = time(NULL);
						save_BLOCKED_TIME();
						printf("ACCOUNT BLOCKED FOR 45 SECONDS\n");
						fflush(stdout);
						exit(0);
					}
					printf("WRONG PIN! %d ATTEMPT(S) LEFT\n", remainingAttempts);
					continue;
				}

				do
				{
					printf("\nACCOUNT MENU:\n1: CHECK BALANCE\n2: WITHDRAW\n3: DEPOSIT\n4: RESET PIN\n5: ACCOUNT DETAILS\n6: EXIT\n");

					while (1) {
						printf("SELECT OPTION: ");
						fgets(inputBuffer, sizeof(inputBuffer), stdin);

						inputBuffer[strcspn(inputBuffer, "\n")] = 0;
						int start = 0;
						while (inputBuffer[start] == ' ' && inputBuffer[start] != '\0') start++;
						int end = strlen(inputBuffer) - 1;
						while (end >= start && inputBuffer[end] == ' ') inputBuffer[end--] = '\0';

						int valid = 1;
						for (int i = start; i <= end; i++) {
							if (!isdigit(inputBuffer[i])) {
								valid = 0;
								break;
							}
						}
						if (!valid || strlen(inputBuffer + start) == 0) {
							printf("INVALID CHARACTERS! ENTER 1-6 ONLY\n");
							continue;
						}

						subOption = atoi(inputBuffer + start);
						if (subOption < 1 || subOption > 6) {
							printf("OPTION MUST BE 1-6\n");
							continue;
						}
						break;
					}

					switch (subOption) {
					case 1:
						printf("CURRENT BALANCE: %lu\n", ACCOUNT_BALANCES[accountIndex]);
						break;

					case 2:
					{
						unsigned long withdrawAmount;
						while (1) {
							printf("ENTER AMOUNT TO WITHDRAW (MULTIPLES OF 100/500 ONLY): ");
							fgets(inputBuffer, sizeof(inputBuffer), stdin);

							inputBuffer[strcspn(inputBuffer, "\n")] = 0;
							int valid = 1;
							for (int i = 0; i < (int)strlen(inputBuffer); i++)
								if (!isdigit(inputBuffer[i]))
								{
									valid = 0;
									break;
								}
							if (!valid)
							{
								printf("INVALID CHARACTERS!\n");
								continue;
							}

							withdrawAmount = strtoul(inputBuffer, NULL, 10);
							if (withdrawAmount <0)
							{
								printf("ENTER POSITIVE AMOUNT!\n");
								continue;
							}
							if (withdrawAmount % 100 != 0 && withdrawAmount % 500 != 0)
							{
								printf("ONLY MULTIPLES OF 100 OR 500 ALLOWED!\n");
								continue;
							}
							if (withdrawAmount > ACCOUNT_BALANCES[accountIndex])
							{
								printf("INSUFFICIENT BALANCE! CURRENT: %lu\n", ACCOUNT_BALANCES[accountIndex]);
								continue;
							}
							if (ACCOUNT_BALANCES[accountIndex] - withdrawAmount < 500)
							{
								printf("MINIMUM BALANCE SHOULD BE 500\n");
								continue;
							}

							WITHDRAW_AMOUNT(accountIndex, withdrawAmount);
							save_BALANCES();
							printf("WITHDRAW SUCCESSFUL! CURRENT BALANCE: %lu\n", ACCOUNT_BALANCES[accountIndex]);
							break;
						}
					}
					break;

					case 3:
					{
						unsigned long depositAmount;
						while (1) {
							printf("ENTER AMOUNT TO DEPOSIT (MULTIPLES OF 100/500 ONLY): ");
							fgets(inputBuffer, sizeof(inputBuffer), stdin);

							inputBuffer[strcspn(inputBuffer, "\n")] = 0;
							int valid = 1;
							for (int i = 0; i < (int)strlen(inputBuffer); i++)
								if (!isdigit(inputBuffer[i])) {
									valid = 0;
									break;
								}
							if (!valid) {
								printf("INVALID CHARACTERS!\n");
								continue;
							}

							depositAmount = strtoul(inputBuffer, NULL, 10);
							if (depositAmount % 100 != 0 && depositAmount % 500 != 0) {
								printf("ONLY MULTIPLES OF 100 OR 500 ALLOWED!\n");
								continue;
							}

							DEPOSIT_AMOUNT(accountIndex, depositAmount);
							save_BALANCES();
							printf("DEPOSIT SUCCESSFUL! CURRENT BALANCE: %lu\n", ACCOUNT_BALANCES[accountIndex]);
							break;
						}
					}
					break;
					case 4: {
						load_BLOCKED_TIME_PIN();
						time_t now = time(NULL);

						if (BLOCKED_TIME_PIN[accountIndex] != 0 && (now - BLOCKED_TIME_PIN[accountIndex]) < 45) {
							printf("%s YOUR ACCOUNT PIN RESET IS BLOCKED! TRY AFTER %ld SECOND(S)\n",
							       ACCOUNT_NAMES[accountIndex], 45 - (now - BLOCKED_TIME_PIN[accountIndex]));
							break;
						}

						int attempts = 3;
						unsigned int oldPin, newPin;
						int verified_old = 0;

						while (attempts > 0) {
							printf("ENTER OLD PIN (4 digits): ");
							if (!fgets(inputBuffer, sizeof(inputBuffer), stdin)) continue;

							inputBuffer[strcspn(inputBuffer, "\n")] = 0;

							int start = 0;
							while (inputBuffer[start] == ' ') start++;
							int len = (int)strlen(inputBuffer + start);
							if (len != 4) {
								printf("INVALID INPUT! PIN MUST BE 4 DIGITS.\n");
								attempts--;
								if (attempts > 0) printf("%d ATTEMPT(S) LEFT\n", attempts);
								continue;
							}

							int valid = 1;
							for (int i = start; i < start + 4; i++)
								if (!isdigit((unsigned char)inputBuffer[i])) valid = 0;

							if (!valid) {
								printf("INVALID INPUT! PIN MUST BE NUMERIC.\n");
								attempts--;
								if (attempts > 0) printf("%d ATTEMPT(S) LEFT\n", attempts);
								continue;
							}

							oldPin = (unsigned int)strtoul(inputBuffer + start, NULL, 10);

							if (oldPin != ACCOUNT_PINS[accountIndex]) {
								attempts--;
								if (attempts > 0) {
									printf("WRONG PIN! %d ATTEMPT(S) LEFT\n", attempts);
									continue;
								} else {
									BLOCKED_TIME_PIN[accountIndex] = time(NULL);
									save_BLOCKED_TIME_PIN();
									printf("%s YOUR ACCOUNT PIN RESET IS BLOCKED FOR 45 SECONDS\n",
									       ACCOUNT_NAMES[accountIndex]);
									break;
								}
							} else {
								verified_old = 1;
								break;
							}
						}

						if (!verified_old)
							break;
						while (1) {
							printf("ENTER NEW 4-DIGIT PIN: ");
							if (!fgets(inputBuffer, sizeof(inputBuffer), stdin)) continue;

							inputBuffer[strcspn(inputBuffer, "\n")] = 0;

							int start = 0;
							while (inputBuffer[start] == ' ') start++;
							int len = (int)strlen(inputBuffer + start);

							if (len != 4) {
								printf("INVALID INPUT! PIN MUST BE 4 DIGITS.\n");
								continue;
							}

							int valid = 1;
							for (int i = start; i < start + 4; i++)
								if (!isdigit((unsigned char)inputBuffer[i])) valid = 0;

							if (!valid) {
								printf("INVALID INPUT! PIN MUST BE NUMERIC.\n");
								continue;
							}

							newPin = (unsigned int)strtoul(inputBuffer + start, NULL, 10);

							if (newPin == ACCOUNT_PINS[accountIndex]) {
								printf("NEW PIN CANNOT BE SAME AS OLD PIN.\n");
								continue;
							}

							ACCOUNT_PINS[accountIndex] = newPin;
							save_pins();
							BLOCKED_TIME_PIN[accountIndex] = 0;
							save_BLOCKED_TIME_PIN();
							printf("PIN RESET SUCCESSFUL!\n");
							break;
						}
					}
					break;

					case 5:
						printf("\nWELCOME %s!\nACCOUNT NUMBER : %llu\nACCOUNT BALANCE: %lu\nMOBILE NUMBER  : %llu\nDOB            : %s\nADDRESS        : %s\n",
						       ACCOUNT_NAMES[accountIndex], ACCOUNT_NUMBERS[accountIndex], ACCOUNT_BALANCES[accountIndex],
						       MOBILE_NUMBERS[accountIndex], DOB[accountIndex], ADDRESSES[accountIndex]);
						break;

					case 6:
						continueFlag = 0;
						break;
					}

					if (continueFlag)
					{
						char invalidChars[50];
						do
						{
							printf("PRESS 1 TO CONTINUE!\nPRESS 2 TO EXIT!\n");

							fgets(inputBuffer, sizeof(inputBuffer), stdin);
							inputBuffer[strcspn(inputBuffer, "\n")] = '\0';

							int invalidIndex = -1;
							invalidChars[0] = '\0';
							if (strlen(inputBuffer) == 0) {
								printf("NO INPUT ENTERED! PLEASE ENTER 1 OR 2.\n");
								strcpy(invalidChars, " ");
								continue;
							}
							if (strlen(inputBuffer) != 1) {
								printf("ONLY ONE DIGIT ALLOWED (1 OR 2).\n");
								strcpy(invalidChars, inputBuffer);
								continue;
							}
							for (int i = 0; i < (int)strlen(inputBuffer); i++) {
								if (inputBuffer[i] < '1' || inputBuffer[i] > '2') {
									invalidChars[++invalidIndex] = inputBuffer[i];
								}
							}
							invalidChars[invalidIndex + 1] = '\0';

							if (strlen(invalidChars) > 0) {
								printf("INVALID CHARACTERS ENTERED: ");
								for (int i = 0; i <= invalidIndex; i++)
									printf("'%c' ", invalidChars[i]);
								printf("\nPLEASE ENTER NUMERIC OPTION!\n");
							}

						} while (strlen(invalidChars) != 0);

					}
					proceed = strtoul(inputBuffer, NULL, 10);

					if (proceed == 2) {
						f = 0;
						printf("\nTHANK YOU\n      VISIT AGAIN\n");
						continueFlag = 0;
					}

				}
				while (f != 0 && continueFlag != 0);

				break;
				case 3:
					printf("\nTHANK YOU\n      VISIT AGAIN\n");
					return 0;

				default:
					printf("INVALID OPTION! TRY AGAIN.\n");
					break;
				}

			}
		}

	}
	while (continueFlag!=0);
EXIT:
	return 0;
}
