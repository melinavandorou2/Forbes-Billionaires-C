/* Forbes Billionaires Data Management System — Programming II, 2024
 * Authors: Melina Vandorou and Adamantia Kaskantami
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct 
{
    int year;
    int month;
    int day;

} mydate;

typedef struct 
{
    int hour;
    int minutes;

} mytime;

typedef struct bilList 
{
    char name[100];
    char cityCountry[100];
    char mainProfession[100];
    char birthCountry[100];
    char sex[2];
    
    mydate birthdate;
    mytime birthtime;

    float totalFortune;
    int billNumber[11];

    struct bilList *next;
    struct bilList *prev;
    
} billionaire;

void dateTimeFix(char *dateTimeStr, mydate *birthdate, mytime *birthtime) 
{
    int day, month, year, hour, minutes;
    
    birthdate->day = 1;
    birthdate->month = 1;
    birthdate->year = 1900;
    birthtime->hour = 0;
    birthtime->minutes = 0;
        
    if (sscanf(dateTimeStr, "%d/%d/%d", &day, &month, &year) == 3) 
    {
        birthdate->day = day;
        birthdate->month = month;
        birthdate->year = year;
    }
    if(sscanf((dateTimeStr + 10), "%d:%d", &hour, &minutes) == 2 || sscanf((dateTimeStr + 2), "%d:%d", &hour, &minutes) == 2)
    {
        birthtime->hour = hour;
        birthtime->minutes = minutes;
    }
    
}

billionaire *createNode(char *name, char *cityCountry ,char *mainProfession, char *birthCountry, char *sex, char *dateTime, float totalFortune) 
{
    billionaire *new;

    // Dynamikh desmeysh gia thn ekastote eggrafh
    new = (billionaire*)malloc(sizeof(billionaire));
    if (new == NULL)
    {
        printf("Den yparxei arketos xwros sthn mnhmh.\n");
        exit(1);
    }
    
    // Eisagwgh dedomenwn sthn lista
    strcpy(new->name, name);
    strcpy(new->cityCountry, cityCountry);
    strcpy(new->mainProfession, mainProfession);
    strcpy(new->birthCountry, birthCountry);
    strcpy(new->sex, sex);

    dateTimeFix(dateTime, &new->birthdate, &new->birthtime);

    new->totalFortune = totalFortune;

    // Dhmiourgia arithmou logariasmou.
    int billnum[11];
    int checkDigit;
    int i;
    
    billnum[10] = 0;

    for(i = 0; i < 10; i++)
    {
        billnum[i] = 1 + rand() % 9; //10 tyxaious arithmous xvwris to digit
    }

    for(i = 9; i > 0; i--)
    {
        billnum[i] = billnum[i] * 2; // *2 tous [9], [7], [5], [3], [1]
        i--;
    }

    for(i = 9; i > 0; i--)
    {
        if(billnum[i] > 9)  //An einai 2psifios na ta prosthetei.
        {
            int a, b;

            a = billnum[i] / 10;
            b = billnum[i] % 10;

            billnum[i] = a + b;
        }
        i--;
    }

    int sum = 0;

    for(i = 0; i < 10; i++)
    {
        sum += billnum[i];
    }

    if(sum % 10 == 0) //An einai pol/sio tou 10
    {
        checkDigit = 0;
    }
    else
    {
        for(i = 0; i < 10; i++)
        {
            if((sum + i) % 10 == 0)
            {
                checkDigit = i;
            }
        }
    }

    billnum[10] = checkDigit; // To checkDigit einai o 11os arithmos.

    for(i = 0; i < 11; i++)
    {
        new->billNumber[i] = billnum[i]; //Eisagwgh tou arithmou logariasmou sto pedio ths listas.
    }

    // Deiktes pou na ginetai h lista 2pla syndedemenh kai kyklikh.
    new->next = new;
    new->prev = new;

    return new;
}


void insert(billionaire **h, billionaire *new) 
{
    if (*h == NULL) 
    {
        *h = new;
    } 
    else 
    {
        billionaire *last;
        last = (*h)->prev;  // Afou einai kuklikh to (*h)->prev einai h dieuthnush mnhmhs tou teleutaiou komvou.
        last->next = new;

        // Diasfalizoume oti h lista tha einai kuklikh.
        new->prev = last;
        new->next = *h;
        (*h)->prev = new;
    }
}

void deleteN(billionaire **head) //Diagrafh teleutaiou komvou (thn pio prosfath prosthhkh sthn lista).
{
    billionaire *tmp1, *tmp2;

    tmp1 = *head;

    if(*head == NULL)
    {
        printf("H lista einai kenh.\n");
    }
    else
    {
        tmp2 = tmp1;

        while((tmp1->next) != *head)
        {
            tmp2 = tmp1;
            tmp1 = tmp1->next;
        }

        if(tmp2 == tmp1)
        {
            free(*head);
            *head = NULL;
        }
        else
        {
            free(tmp1);
            tmp2->next = *head;
            (*head)->prev = tmp2;
        }
    }
}

void deleteO(billionaire **head) //Diagrafh prwtou komvou (thn prwths prosthhkhs sthn lista).
{
    billionaire *tmp1, *tmp2;

    tmp1 = (*head)->prev;
    tmp2 = *head;

    if(*head == NULL)
    {
        printf("H lista einai kenh.\n");
    }
    else
    {   
        if((*head)->next == *head)
        {
            free(*head);
            *head = NULL;
        }
        else
        {
            *head = tmp2->next;
            (*head)->prev = tmp1;
            tmp1->next = *head;
            free(tmp2); 
        }
    }
}

void printList(billionaire *h) 
{
    if (h == NULL) 
    {
        printf("H lista einai kenh\n");
        return;
    }

    billionaire *tmp = h;
    int *bill;
    int i;
    do 
    {
        printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
        tmp->name, tmp->cityCountry, tmp->mainProfession, tmp->birthCountry, tmp->sex,
        tmp->birthdate.day, tmp->birthdate.month, tmp->birthdate.year,
        tmp->birthtime.hour, tmp->birthtime.minutes, tmp->totalFortune);
        
        //Print gia ton arithmo logariasmou 
        for(i = 0; i < 5; i++)
        {
            printf("%d",tmp->billNumber[i]);
        }
        printf("-");
        for(i = 5; i < 10; i++)
        {
            printf("%d",tmp->billNumber[i]);
        }
        printf("-%d\n",tmp->billNumber[10]);


        tmp = tmp->next;

    }while (tmp != h); // Elegxei thn kefalh gia na stamathsei h ektupwsh (kuklikh lista).
    printf("\n");
}

void metatrophXarakthrwn(char *x)
{
    int i;
    for(i = 0; x[i] != '\0'; i++)
    {
        x[i] = tolower(x[i]); // Gia na douleyoumai me mikra grammata sthn strstr.
    }
}

int main(void) 
{
    billionaire *head = NULL;

    char command[100];
    char stoixeia[200];

    int i;
    char *y[50];

    float sum = 0;

    int find = 0;

    // Arxikopoihsh ths rand().
    srand(time(NULL));

    while(1)
    {
        printf("An thes na kaneis eksodo, grapse exit.\n");
        printf("An thes na prostheseis neo disekatommyriouxo sthn lista, grapse newbil kai ta stoixeia.\n");
        printf("An thes deis to synolo twn periousiwn, grapse sum.\n");
        printf("An thes na deis thn lista onomatwn kai ta stoixeia tous, grapse findN * (h) findC * (h) findS *.\n");
        printf("An thes na psakseis ena alfarithmhtiko onomatos sth lista, grape findN.\n");
        printf("An thes na psakseis ena alfarithmhtiko polhs sth lista, grape findC.\n");
        printf("An thes na psakseis ena alfarithmhtiko epaggelmatos sth lista, grape findS.\n");
        printf("Grapse print+ <arithmos periousias> h <hmeromhnia> h <wra> gia na deis tous megistanes pou exoun megalyterh periousia h gennhthhkan meta thn wra pou edwses.\n");
        printf("Grapse print- <arithmos periousias> h <hmeromhnia> h <wra> gia na deis tous megistanes pou exoun mikroterh periousia h gennhthhkan prin thn wra pou edwses.\n");
        printf("Grapse print= <arithmos periousias> h <hmeromhnia> h <wra> gia na deis tous megistanes pou exoun ish periousia h gennhthhkan thn wra pou edwses.\n");
        printf("An thes na diagrapseis thn pio prosfath kataxwrhsh, grapse deleteN.\n");
        printf("An thes na diagrapseis thn pio palia kataxwrhsh, grapse deleteO.\n");
        printf("An thes na apothhkeuseis thn lista se ena neo arxeio, grapse save <onona arxeiou>.\n");
        printf("An thes na fortwseis dedomena apo ena hdh yparxon arxeio sth lista, grapse load <arithmos disekatommyriouxwn> <onoma arxeiou>.\n");

        printf("$> ");


        scanf("%s", command);

        if(strcmp(command, "exit") == 0) //Eksodos.
        {
            printf("Pragmatopoieitai eksodos...\n");
            exit(1);
        }
        else if(strcmp(command, "newbil") == 0) // Eisagwgh megistana apo ton xrhsth.
        {
            scanf(" %[^\n]", stoixeia);

            y[0] = strtok(stoixeia, "; "); // Xwrizei to name.

            if(y[0] == NULL)
            {
                printf("No test to search.\n");
                exit(0);
            }

            for(i = 1; i < 50; i++)
            {
                y[i] = strtok(NULL,"; "); // y[i] = Xwrizei ta ypoloipa mexri na brei ;.

                if(y[i] == NULL)
                {
                    break;
                }
            }
            
            char result[100] = ""; //Periexei onoma kai epitheto. 

            strcpy(result, y[0]);
            strcat(result, " ");
            strcat(result, y[1]); 

            // Dimiourgia gia ena alfarithhmiko hm kai wras.
            char dateTime[100] = "";

            strcpy(dateTime, y[6]); // Antigrafh
            strcat(dateTime, " "); // Syneenwsh 
            strcat(dateTime, y[7]);

            // Morfopoihsh gia to onomatepwnumo. (Apothikeuoume sthn lista me morfh Maria Theo)
            int arxhLekshs = 0;
            for(i = 0; result[i] != '\0'; i++)
            {      
                if(arxhLekshs == 0 && isalpha(result[i]))   // Katalavainoume oti ksekinaei h leksh kai oti exoume gramma. 
                {
                    result[i] = toupper(result[i]);   // Kanoume to 1o gramma megalo.
                    arxhLekshs = 1;                        // Den eimaste pia sthn arxh ths lekshs.
                }
                else
                {
                    result[i] = tolower(result[i]); // Afou den eimaste sthn arxh ta metatrepei se mikra.
                }

                if(isspace(result[i])) // Otan blepeis keno.
                {
                    arxhLekshs = 0;  // Otan vrei keno tote mhdenizei h leksh kai katalavanei oti eimaste pali sthn arxh ths lekshs.
                }
            }

            // Morfopoihsh gia thn polh kai th xwra drasthriothtas.
            char cityCountry[100], city[100], country[100];

            strcpy(cityCountry, y[2]);
            char *token = strtok(cityCountry, "/");

            if (token != NULL) 
            {
                strcpy(city, token);
            } 
            else 
            {
                strcpy(city, "Unknown");
            }

            token = strtok(NULL, "/");

            if (token != NULL) 
            {
                strcpy(country, token);
            } 
            else 
            {
                strcpy(country, "Unknown");
            }

            if (strcmp(city, "?") == 0)
            {
                strcpy(city, "Unknown");
            }

            if (strcmp(country, "?") == 0) 
            {
                strcpy(country, "Unknown");
            }

            sprintf(cityCountry, "%s/%s", city, country); // Ta ennwnei kai ta bazei ston pinaka.


            //Elegxos gia thn perousia na einai > 0.
            if(atof(y[7]) < 0) // alpha to float
            {
                printf("H synolikh periousia den mporei na einai arnhtikos arithmos.\n");
                continue;
            }

            //Elegxos gia to sex na einai F h M.
            if(!(strcmp(y[6], "F") || strcmp(y[6], "M")))
            {
                printf("Lathos ekxwrhsh fulou. 'F' 'M'.\n");
                continue;
            }

            billionaire *billionaire1 = createNode(result, cityCountry, y[3], y[4], y[5], dateTime, atof(y[8]));   // Ftiaxnei ton kombo.
            
            insert(&head, billionaire1); //Eisagwgh neou kombou sthn lista.
            printList(head); // Ektypwsh listas.
            
        }
        else if(strcmp(command, "sum") == 0) //Ypologismos total sum me thn entolh sum.
        {
            if(head == NULL)
            {
                printf("H lista einai kenh.\n");
            }
            else
            {
                billionaire *tmpSum = head;

                do
                {
                    sum = sum + tmpSum->totalFortune;

                    tmpSum = tmpSum->next;
                
                } while (tmpSum != head);

                printf("To synolo twn periousiwn einai %f dis.\n", sum);
                
            }

        }
        else if(strcmp(command, "findN") == 0) // Kanoume thn FindN.
        {
            scanf(" %[^\n]", stoixeia);

            if(strcmp(stoixeia, "*") == 0) //Ektypwnei olh thn lista.
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    printList(head);
                }    
            }
            else
            {
                metatrophXarakthrwn(stoixeia); //Ta kanei ola mikra.

                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    billionaire *tmpName = head;
                    

                    char names[100];

                    do
                    {
                        strcpy(names, tmpName->name); //Antigrafoume ta onomata tis ekastote eggrafhs se enan neo char pinaka.

                        metatrophXarakthrwn(names); // Ta kanoume mikra.

                        if(strstr(names, stoixeia) != NULL) // H strstr elegxei an to alfarithmiko pou edwse o xrhsths, yparxei se kapoia apo ta onomata.
                        {
                            printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                            tmpName->name, tmpName->cityCountry, tmpName->mainProfession, tmpName->birthCountry, tmpName->sex,
                            tmpName->birthdate.day, tmpName->birthdate.month, tmpName->birthdate.year,
                            tmpName->birthtime.hour, tmpName->birthtime.minutes, tmpName->totalFortune);
                            //Print gia ton arithmo logariasmou 
                            for(i = 0; i < 5; i++)
                            {
                                printf("%d",tmpName->billNumber[i]);
                            }
                            printf("-");
                            for(i = 5; i < 10; i++)
                            {
                                printf("%d",tmpName->billNumber[i]);
                            }
                            printf("-%d\n",tmpName->billNumber[10]);

                            find = 1;
                        }

                        tmpName = tmpName->next;

                    } while(tmpName != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                    
                }
            }   
        }
        else if(strcmp(command, "findC") == 0) // Kanoume thn FindC.
        {
            scanf(" %[^\n]", stoixeia);

            if(strcmp(stoixeia, "*") == 0) //Ektypwnei olh thn lista.
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    printList(head);
                }    
            }
            else
            {
                metatrophXarakthrwn(stoixeia); //Ta kanei ola mikra.

                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    billionaire *tmpCity = head;

                    char cities[100];
                    

                    do
                    {
                        strcpy(cities, tmpCity->cityCountry); //Antigrafoume ta onomata tis ekastote eggrafhs se enan neo char pinaka.

                        metatrophXarakthrwn(cities); // Ta kanoume mikra.

                        if(strstr(cities, stoixeia) != NULL) // H strstr elegxei an to alfarithmiko pou edwse o xrhsths, yparxei se kapoia apo ta onomata.
                        {
                            printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                            tmpCity->name, tmpCity->cityCountry, tmpCity->mainProfession, tmpCity->birthCountry, tmpCity->sex,
                            tmpCity->birthdate.day, tmpCity->birthdate.month, tmpCity->birthdate.year,
                            tmpCity->birthtime.hour, tmpCity->birthtime.minutes, tmpCity->totalFortune);
                            //Print gia ton arithmo logariasmou 
                            for(i = 0; i < 5; i++)
                            {
                                printf("%d",tmpCity->billNumber[i]);
                            }
                            printf("-");
                            for(i = 5; i < 10; i++)
                            {
                                printf("%d",tmpCity->billNumber[i]);
                            }
                            printf("-%d\n",tmpCity->billNumber[10]);

                            find = 1;
                        }

                        tmpCity = tmpCity->next;

                    } while(tmpCity != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                    
                }
            }   

        }
        else if(strcmp(command, "findS") == 0) // Kanoume thn FindS.
        {
            scanf(" %[^\n]", stoixeia);

            if(strcmp(stoixeia, "*") == 0) //Ektypwnei olh thn lista.
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    printList(head);
                }    
            }
            else
            {
                metatrophXarakthrwn(stoixeia); //Ta kanei ola mikra.

                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    billionaire *tmpS = head;

                    char s[100];
                    
                    do
                    {
                        strcpy(s, tmpS->mainProfession); //Antigrafoume ta onomata tis ekastote eggrafhs se enan neo char pinaka.

                        metatrophXarakthrwn(s); // Ta kanoume mikra.

                        if(strstr(s, stoixeia) != NULL) // H strstr elegxei an to alfarithmiko pou edwse o xrhsths, yparxei se kapoia apo ta onomata.
                        {
                            printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                            tmpS->name, tmpS->cityCountry, tmpS->mainProfession, tmpS->birthCountry, tmpS->sex,
                            tmpS->birthdate.day, tmpS->birthdate.month, tmpS->birthdate.year,
                            tmpS->birthtime.hour, tmpS->birthtime.minutes, tmpS->totalFortune);

                            //Print gia ton arithmo logariasmou 
                            for(i = 0; i < 5; i++)
                            {
                                printf("%d",tmpS->billNumber[i]);
                            }
                            printf("-");
                            for(i = 5; i < 10; i++)
                            {
                                printf("%d",tmpS->billNumber[i]);
                            }
                            printf("-%d\n",tmpS->billNumber[10]);

                            find = 1;
                        }

                        tmpS = tmpS->next;

                    }while(tmpS != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                    
                }
            }

        }
        else if(strcmp(command, "print+") == 0) //Kanoume thn print+ 
        {
            int sunthikh = 0;
            int sunthikh1 = 0;
            int sunthikh2 = 0;
            


            scanf(" %[^\n]", stoixeia);

            for(i = 0; stoixeia[i] != '\0'; i++)
            {
                if((isdigit(stoixeia[i])) && (stoixeia[5] != '/' && stoixeia[1] != ':' && stoixeia[2] != ':')) //An einai arithmos
                {
                    sunthikh = 1;
                }
                else
                {
                    sunthikh = 0;
                }

                if(stoixeia[i] == '/') //An einai hmeromhnia
                {
                    sunthikh1 = 1;
                    
                }

                if(stoixeia[i] == ':') //An einai wra
                {
                    sunthikh2 = 1;
                    
                }

            }
            if(sunthikh == 1) //An einai arithmos periousias
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.");
                }
                else
                {

                    billionaire *tmpPlus = head;
                    printf("Ta stoixeia %s\n", stoixeia);
                    do
                    {
                        if(tmpPlus->totalFortune > atof(stoixeia))
                        {
                            printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                            tmpPlus->name, tmpPlus->cityCountry, tmpPlus->mainProfession, tmpPlus->birthCountry, tmpPlus->sex,
                            tmpPlus->birthdate.day, tmpPlus->birthdate.month, tmpPlus->birthdate.year,
                            tmpPlus->birthtime.hour, tmpPlus->birthtime.minutes, tmpPlus->totalFortune);

                            //Print gia ton arithmo logariasmou 
                            for(i = 0; i < 5; i++)
                            {
                                printf("%d",tmpPlus->billNumber[i]);
                            }
                            printf("-");
                            for(i = 5; i < 10; i++)
                            {
                                printf("%d",tmpPlus->billNumber[i]);
                            }
                            printf("-%d\n",tmpPlus->billNumber[10]);

                            find = 1;

                        }

                        tmpPlus = tmpPlus->next;

                    }while(tmpPlus != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
            }
            
            if(sunthikh1 == 1) //An einai hmeromhnia me print+
            {

                
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {

                    billionaire *tmpDate = head;
                    
                    mydate DayMonthYear;
                    mydate *DayMonthYear1 = &DayMonthYear;

                    if(sscanf(stoixeia, "%d/%d/%d", &DayMonthYear.day, &DayMonthYear.month, &DayMonthYear.year) == 3)
                    {
                        do
                        {
                            if(tmpDate->birthdate.year > DayMonthYear1->year || (tmpDate->birthdate.year == DayMonthYear1->year  && tmpDate->birthdate.month > DayMonthYear1->month) ||
                            (tmpDate->birthdate.year == DayMonthYear1->year && tmpDate->birthdate.month == DayMonthYear1->month && tmpDate->birthdate.day > DayMonthYear1->day))
                            {
                                printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                                tmpDate->name, tmpDate->cityCountry, tmpDate->mainProfession, tmpDate->birthCountry, tmpDate->sex,
                                tmpDate->birthdate.day, tmpDate->birthdate.month, tmpDate->birthdate.year,
                                tmpDate->birthtime.hour, tmpDate->birthtime.minutes, tmpDate->totalFortune);

                                //Print gia ton arithmo logariasmou 
                                for(i = 0; i < 5; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-");
                                for(i = 5; i < 10; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-%d\n",tmpDate->billNumber[10]);

                                find = 1;
                            }
                            tmpDate = tmpDate->next;
                        }while (tmpDate != head);
                    } 

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
                
            }

            if(sunthikh2 == 1) //An einai wra me print+
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    billionaire *tmpDate = head;

                    do
                    {
                        mytime DayMonthYear;
                        mytime *DayMonthYear1 = &DayMonthYear;

                        if(sscanf(stoixeia, "%d:%d", &DayMonthYear.hour, &DayMonthYear.minutes) == 2)
                        {
                            if(tmpDate->birthtime.hour > DayMonthYear1->hour || (tmpDate->birthtime.hour == DayMonthYear1->hour  && tmpDate->birthtime.minutes > DayMonthYear1->minutes))
                            {
                                printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                                tmpDate->name, tmpDate->cityCountry, tmpDate->mainProfession, tmpDate->birthCountry, tmpDate->sex,
                                tmpDate->birthdate.day, tmpDate->birthdate.month, tmpDate->birthdate.year,
                                tmpDate->birthtime.hour, tmpDate->birthtime.minutes, tmpDate->totalFortune);

                                //Print gia ton arithmo logariasmou 
                                for(i = 0; i < 5; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-");
                                for(i = 5; i < 10; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-%d\n",tmpDate->billNumber[10]);

                                find = 1;
                            }
                        }
                        tmpDate = tmpDate->next;
                        
                    } while (tmpDate != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
            }
        }
        else if(strcmp(command, "print-") == 0) //Kanoume thn print- 
        {
            int sunthikh = 0;
            int sunthikh1 = 0;
            int sunthikh2 = 0;


            scanf(" %[^\n]", stoixeia);

            for(i = 0; stoixeia[i] != '\0'; i++)
            {
                if((isdigit(stoixeia[i])) && (stoixeia[5] != '/' && stoixeia[1] != ':' && stoixeia[2] != ':')) //An einai arithmos
                {
                    sunthikh = 1;
                }
                else
                {
                    sunthikh = 0;
                }

                if(stoixeia[i] == '/') //An einai hmeromhnia
                {
                    sunthikh1 = 1;
                    
                }

                if(stoixeia[i] == ':') //An einai wra
                {
                    sunthikh2 = 1;
                    
                }

            }
            if(sunthikh == 1) //An einai arithmos periousias
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.");
                }
                else
                {
                    billionaire *tmpPlus = head;

                    do
                    {
                        if(tmpPlus->totalFortune < atof(stoixeia))
                        {
                            printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                            tmpPlus->name, tmpPlus->cityCountry, tmpPlus->mainProfession, tmpPlus->birthCountry, tmpPlus->sex,
                            tmpPlus->birthdate.day, tmpPlus->birthdate.month, tmpPlus->birthdate.year,
                            tmpPlus->birthtime.hour, tmpPlus->birthtime.minutes, tmpPlus->totalFortune);

                            //Print gia ton arithmo logariasmou 
                            for(i = 0; i < 5; i++)
                            {
                                printf("%d",tmpPlus->billNumber[i]);
                            }
                            printf("-");
                            for(i = 5; i < 10; i++)
                            {
                                printf("%d",tmpPlus->billNumber[i]);
                            }
                            printf("-%d\n",tmpPlus->billNumber[10]);

                            find = 1;

                        }

                        tmpPlus = tmpPlus->next;

                    }while(tmpPlus != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
                
            }
            
            if(sunthikh1 == 1) //An einai hmeromhnia me print-
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    billionaire *tmpDate = head;

                    do
                    {
                        mydate DayMonthYear;
                        mydate *DayMonthYear1 = &DayMonthYear;

                        if(sscanf(stoixeia, "%d/%d/%d", &DayMonthYear.day, &DayMonthYear.month, &DayMonthYear.year) == 3)
                        {
                            if(tmpDate->birthdate.year < DayMonthYear1->year || (tmpDate->birthdate.year == DayMonthYear1->year  && tmpDate->birthdate.month < DayMonthYear1->month) ||
                            (tmpDate->birthdate.year == DayMonthYear1->year && tmpDate->birthdate.month == DayMonthYear1->month && tmpDate->birthdate.day < DayMonthYear1->day))
                            {
                                printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                                tmpDate->name, tmpDate->cityCountry, tmpDate->mainProfession, tmpDate->birthCountry, tmpDate->sex,
                                tmpDate->birthdate.day, tmpDate->birthdate.month, tmpDate->birthdate.year,
                                tmpDate->birthtime.hour, tmpDate->birthtime.minutes, tmpDate->totalFortune);

                                //Print gia ton arithmo logariasmou 
                                for(i = 0; i < 5; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-");
                                for(i = 5; i < 10; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-%d\n",tmpDate->billNumber[10]);

                                find = 1;
                            }
                        }

                        tmpDate = tmpDate->next;

                    } while (tmpDate != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
                
            }
            if(sunthikh2 == 1) //An einai wra me print-
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {
                    billionaire *tmpDate = head;

                    do
                    {
                        mytime DayMonthYear;
                        mytime *DayMonthYear1 = &DayMonthYear;

                        if(sscanf(stoixeia, "%d:%d", &DayMonthYear.hour, &DayMonthYear.minutes) == 2)
                        {
                            if(tmpDate->birthtime.hour < DayMonthYear1->hour || (tmpDate->birthtime.hour == DayMonthYear1->hour  && tmpDate->birthtime.minutes < DayMonthYear1->minutes))
                            {
                                printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                                tmpDate->name, tmpDate->cityCountry, tmpDate->mainProfession, tmpDate->birthCountry, tmpDate->sex,
                                tmpDate->birthdate.day, tmpDate->birthdate.month, tmpDate->birthdate.year,
                                tmpDate->birthtime.hour, tmpDate->birthtime.minutes, tmpDate->totalFortune);

                                //Print gia ton arithmo logariasmou 
                                for(i = 0; i < 5; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-");
                                for(i = 5; i < 10; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-%d\n",tmpDate->billNumber[10]);

                                find = 1;
                            }
                        }
                        tmpDate = tmpDate->next;
                        
                    } while (tmpDate != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
            }
        }
        else if(strcmp(command, "print=") == 0) //Kanoume thn print=
        {
            int sunthikh = 0;
            int sunthikh1 = 0;
            int sunthikh2 = 0;

            scanf(" %[^\n]", stoixeia);

            for(i = 0; stoixeia[i] != '\0'; i++)
            {
                if((isdigit(stoixeia[i])) && (stoixeia[5] != '/' && stoixeia[1] != ':' && stoixeia[2] != ':')) //An einai arithmos
                {
                    sunthikh = 1;
                }
                else
                {
                    sunthikh = 0;
                }

                if(stoixeia[i] == '/') //An einai hmeromhnia
                {
                    sunthikh1 = 1;
                    
                }

                if(stoixeia[i] == ':') //An einai wra
                {
                    sunthikh2 = 1;
                    
                }

            }
            if(sunthikh == 1) //An einai arithmos periousias
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.");
                }
                else
                {

                    billionaire *tmpPlus = head;

                    do
                    {
                        if(tmpPlus->totalFortune == atof(stoixeia))
                        {
                            printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                            tmpPlus->name, tmpPlus->cityCountry, tmpPlus->mainProfession, tmpPlus->birthCountry, tmpPlus->sex,
                            tmpPlus->birthdate.day, tmpPlus->birthdate.month, tmpPlus->birthdate.year,
                            tmpPlus->birthtime.hour, tmpPlus->birthtime.minutes, tmpPlus->totalFortune);

                            //Print gia ton arithmo logariasmou 
                            for(i = 0; i < 5; i++)
                            {
                                printf("%d",tmpPlus->billNumber[i]);
                            }
                            printf("-");
                            for(i = 5; i < 10; i++)
                            {
                                printf("%d",tmpPlus->billNumber[i]);
                            }
                            printf("-%d\n",tmpPlus->billNumber[10]);

                            find = 1;

                        }

                        tmpPlus = tmpPlus->next;

                    }while(tmpPlus != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
                
            }
            
            if(sunthikh1 == 1) //An einai hmeromhnia me print=
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {

                    billionaire *tmpDate = head;

                    do
                    {
                        mydate DayMonthYear;
                        mydate *DayMonthYear1 = &DayMonthYear;

                        if(sscanf(stoixeia, "%d/%d/%d", &DayMonthYear.day, &DayMonthYear.month, &DayMonthYear.year) == 3)
                        {
                            if(tmpDate->birthdate.year == DayMonthYear1->year && tmpDate->birthdate.month == DayMonthYear1->month && tmpDate->birthdate.day == DayMonthYear1->day)
                            {
                                printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                                tmpDate->name, tmpDate->cityCountry, tmpDate->mainProfession, tmpDate->birthCountry, tmpDate->sex,
                                tmpDate->birthdate.day, tmpDate->birthdate.month, tmpDate->birthdate.year,
                                tmpDate->birthtime.hour, tmpDate->birthtime.minutes, tmpDate->totalFortune);

                                //Print gia ton arithmo logariasmou 
                                for(i = 0; i < 5; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-");
                                for(i = 5; i < 10; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-%d\n",tmpDate->billNumber[10]);

                                find = 1;
                            }
                        }

                        tmpDate = tmpDate->next;

                    } while (tmpDate != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
                
            }
            if(sunthikh2 == 1) //An einai wra me print=
            {
                if(head == NULL)
                {
                    printf("H lista einai kenh.\n");
                }
                else
                {

                    billionaire *tmpDate = head;

                    do
                    {
                        mytime DayMonthYear;
                        mytime *DayMonthYear1 = &DayMonthYear;

                        if(sscanf(stoixeia, "%d:%d", &DayMonthYear.hour, &DayMonthYear.minutes) == 2)
                        {
                            if(tmpDate->birthtime.hour == DayMonthYear1->hour &&  tmpDate->birthtime.minutes == DayMonthYear1->minutes)
                            {
                                printf("%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", 
                                tmpDate->name, tmpDate->cityCountry, tmpDate->mainProfession, tmpDate->birthCountry, tmpDate->sex,
                                tmpDate->birthdate.day, tmpDate->birthdate.month, tmpDate->birthdate.year,
                                tmpDate->birthtime.hour, tmpDate->birthtime.minutes, tmpDate->totalFortune);

                                //Print gia ton arithmo logariasmou 
                                for(i = 0; i < 5; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-");
                                for(i = 5; i < 10; i++)
                                {
                                    printf("%d",tmpDate->billNumber[i]);
                                }
                                printf("-%d\n",tmpDate->billNumber[10]);

                                find = 1;
                            }
                        }
                        tmpDate = tmpDate->next;
                        
                    } while (tmpDate != head);

                    if(!find) //==0
                    {
                        printf("H anazhthsh den yparxei.\n");
                    }
                }
            }
        }
        else if(strcmp(command, "deleteN") == 0) //Kanoume thn deleteN.
        {
            deleteN(&head);
            printList(head);
        }
        else if(strcmp(command, "deleteO") == 0) //Kanoume thn deleteO.
        {
            deleteO(&head);
            printList(head);
        }
        else if(strcmp(command, "save") == 0) // Kanoume save to arxeio.
        {
            scanf(" %[^\n]", stoixeia);

            FILE *myFile = fopen(stoixeia, "w"); // Dhlwsh arxeiou & anoigma arxeiou.

            if(myFile == NULL) //An den anoikse.
            {
                printf("Error: fopen() failed\n");
                exit(1);
            }

            if (head == NULL) 
            {
                fprintf(myFile,"H lista einai kenh.\n");
            }
            else
            {

                billionaire *tmp = head;

                do 
                {
                    fprintf(myFile,"%s, %s, %s, %s, %s, %02d-%02d-%04d, %02d:%02d, %f, ", tmp->name, tmp->cityCountry, tmp->mainProfession, tmp->birthCountry, tmp->sex,
                    tmp->birthdate.day, tmp->birthdate.month, tmp->birthdate.year,
                    tmp->birthtime.hour, tmp->birthtime.minutes, tmp->totalFortune);

                    //Print gia ton arithmo logariasmou 
                    for(i = 0; i < 5; i++)
                    {
                        fprintf(myFile, "%d",tmp->billNumber[i]);
                    }
                    for(i = 5; i < 10; i++)
                    {
                        fprintf(myFile, "%d",tmp->billNumber[i]);
                    }
                    fprintf(myFile, "-%d\n",tmp->billNumber[10]);

                    tmp = tmp->next;

                }while (tmp != head); // Elegxei thn kefalh gia na stamathsei h ektupwsh (kuklikh lista).
                fprintf(myFile, "\n");
            }

            fclose(myFile); //Kleisimo arxeiou.
        }
        else if(strcmp(command, "load") == 0) // Kanoume load, pairneis dedomena apo to arxeio.
        {
            int arithmos;
            char nameFile[100];
            char pinArithmou[100];
            int synthhkh = 0;
            int j;

            scanf(" %[^\n]", stoixeia);
            sscanf(stoixeia, "%d %s", &arithmos, &nameFile);

            sprintf(pinArithmou, "%d", arithmos); // To pinArithmo exei mesa tou ton arithmo.

            for(i = 0; pinArithmou[i] != '\0'; i++)
            {
                if((isdigit(pinArithmou[i]))) //An einai arithmos
                {
                    synthhkh = 1;
                }
                else
                {
                    synthhkh = 0;
                }
            }

            if(synthhkh == 1)
            {
                FILE *myFile = fopen(nameFile, "r"); // Dhlwsh arxeiou & anoigma arxeiou.

                if(myFile == NULL) //An den anoikse.
                {
                    printf("Error: fopen() failed\n");
                    exit(1);
                }

                for(j = 0; j < arithmos; j++)
                {
                    char name[100], cityCountry[100], mainProfession[100], birthCountry[100], sex[2], dateTime[50];
                    int arithmosPediwn;
                    char totalFortune[100];
                    char *x[100];
                    char result[100];
                    
                    arithmosPediwn = fscanf(myFile, "%99[^;]; %99[^;]; %99[^;]; %99[^;]; %1[^;]; %99[^;]; %[^\n]\n", name, cityCountry, mainProfession, birthCountry, sex, dateTime, totalFortune);

                    if(arithmosPediwn == 7)
                    {
                        x[0] = totalFortune;
                        strcpy(result, x[0]);

                        for(i = 0; totalFortune[i] != '\0'; i++) // Sto arxeio h periousia einai me , kai emeis to kanoume me . giati einai float
                        {
                            if(totalFortune[i] == ',')
                            {
                                x[0] = strtok(totalFortune, ",");

                                if(x[0] == NULL)
                                {
                                    printf("No test to search.\n");
                                    exit(0);
                                }

                                x[1] = strtok(NULL,",");

                                strcpy(result, x[0]);
                                strcat(result, ".");
                                strcat(result, x[1]);
                            }
                            
                        }    
                        
                        billionaire *new1 = createNode(name, cityCountry, mainProfession, birthCountry, sex, dateTime, atof(result)); 

                        insert(&head, new1);
                    }
                    else 
                    {
                        if(feof(myFile)) // Eftase sto telos tou arxeiou 
                        {
                            break;
                        }
                    }

                }

                if(!arithmos) //==0
                {
                    printf("Den kataxwrhthike kamia nea eggrafh.\n");
                }
                else if(j < arithmos)
                {
                    printf("To arxeio den periexei toses eggrafes.\n");
                }
                else
                {
                    printf("Oi kataxwrhseis eginan me epityxia!\n");
                }

                fclose(myFile); //Kleisimo arxeiou.
                printList(head);

            }
            else
            {
                printf("Syntaktiko lathos. H swsth morfh einai load <arithmos> <onoma_arxeiou>\n");
            }

        }
        else
        {
            printf("Syntaktiko lathos.\n");
        }
    }

    // Free
    if(head == NULL)
    {
        exit(1);
    }

    billionaire *a = head;
    billionaire *b;

    do
    {
        b = a->next;
        free(a);
        a = b;

    }while(a != head);
    

    return 0;
}
