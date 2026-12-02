#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int equalIgnoreCase(const char *a,const char *b) {
    while(*a&&*b) { if(tolower((unsigned char)*a)!=tolower((unsigned char)*b)) return 0; a++;b++; }
    return *a==*b;
}
int isValidRoll(const char *roll) {
    int len=0;
    while(roll[len]) { if(!isalnum((unsigned char)roll[len])) return 0; len++; }
    return len>=6&&len<=12;
}
void sortSeats(Seat *a,int n) {
    int i,j; Seat t;
    for(i=0;i<n-1;i++) for(j=0;j<n-i-1;j++)
        if(strcmp(a[j].rollNumber,a[j+1].rollNumber)>0) { t=a[j];a[j]=a[j+1];a[j+1]=t; }
}
void assignSeats(Seat *a,int n,int cap) {
    int i;
    for(i=0;i<n;i++) {
        int hall=i/cap+1, seat=i%cap+1;
        a[i].hallNumber=hall;
        snprintf(a[i].seatNumber,sizeof a[i].seatNumber,"H%d-S%02d",hall,seat);
    }
}
int main(void) {
    Seat *a=NULL,*tmp;
    int n=0,cap,choice,i,j;
    printf("Hall capacity: "); scanf("%d",&cap);
    if(cap<=0) return 1;
    do {
        printf("\n1 Add student  2 Remove by roll  3 Search  4 Display  0 Exit\nChoice: ");
        scanf("%d",&choice);
        if(choice==1) {
            char name[200],roll[100];
            printf("Student name: "); scanf(" %199[^\n]",name);
            do { printf("Roll (6-12 alphanumeric characters): "); scanf("%99s",roll); }
            while(!isValidRoll(roll));
            for(i=0;i<n;i++) if(equalIgnoreCase(a[i].rollNumber,roll)) break;
            if(i<n) { puts("Duplicate roll rejected."); continue; }
            tmp=realloc(a,(n+1)*sizeof *a); if(!tmp) { puts("Allocation failed."); continue; }
            a=tmp;
            a[n].studentName=malloc(strlen(name)+1);
            if(!a[n].studentName) { puts("Name allocation failed."); continue; }
            strcpy(a[n].studentName,name);
            strcpy(a[n].rollNumber,roll);
            n++; sortSeats(a,n); assignSeats(a,n,cap);
        } else if(choice==2) {
            char roll[100]; printf("Roll to remove: "); scanf("%99s",roll);
            for(i=0;i<n;i++) if(equalIgnoreCase(a[i].rollNumber,roll)) break;
            if(i==n) puts("Student not found.");
            else {
                free(a[i].studentName);
                for(j=i;j<n-1;j++) a[j]=a[j+1];
                n--;
                if(n==0) { free(a); a=NULL; }
                else { tmp=realloc(a,n*sizeof *a); if(tmp) a=tmp; assignSeats(a,n,cap); }
            }
        } else if(choice==3) {
            char roll[100]; printf("Roll to search: "); scanf("%99s",roll);
            for(i=0;i<n;i++) if(equalIgnoreCase(a[i].rollNumber,roll)) break;
            if(i==n) puts("Not found."); else printf("%s: %s, Hall %d\n",a[i].studentName,a[i].seatNumber,a[i].hallNumber);
        } else if(choice==4) {
            int hall;
            sortSeats(a,n); assignSeats(a,n,cap);
            for(hall=1;hall<=(n+cap-1)/cap;hall++) {
                printf("\nHall %d\n",hall);
                for(i=0;i<n;i++) if(a[i].hallNumber==hall)
                    printf("%-25s %-15s %s\n",a[i].studentName,a[i].rollNumber,a[i].seatNumber);
            }
        }
    } while(choice!=0);
    for(i=0;i<n;i++) free(a[i].studentName);
    free(a);
    return 0;
}
