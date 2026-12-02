#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int day,month,year; } Date;
typedef struct {
    char bookTitle[60],memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int leap(int y) { return y%400==0 || (y%4==0 && y%100!=0); }
int daysInMonth(int m,int y) {
    int d[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(m==2&&leap(y)) return 29;
    return m>=1&&m<=12?d[m-1]:0;
}
void calculateDueDate(Checkout *c) {
    c->dueDate=c->checkoutTime;
    while(c->returnDueDays-->0) {
        c->dueDate.day++;
        if(c->dueDate.day>daysInMonth(c->dueDate.month,c->dueDate.year)) {
            c->dueDate.day=1; c->dueDate.month++;
            if(c->dueDate.month>12) { c->dueDate.month=1; c->dueDate.year++; }
        }
    }
}
int dateToDays(Date d) {
    int y,days=0;
    for(y=1;y<d.year;y++) days+=leap(y)?366:365;
    for(y=1;y<d.month;y++) days+=daysInMonth(y,d.year);
    return days+d.day;
}
int main(void) {
    Checkout *a=NULL,*tmp;
    int n=0,choice,i,j;
    do {
        printf("\n1 Checkout 2 Return book 3 Overdue report 4 List records 0 Exit\nChoice: ");
        scanf("%d",&choice);
        if(choice==1) {
            Checkout c; int count=0;
            printf("Book title: "); scanf(" %59[^\n]",c.bookTitle);
            printf("Member ID: "); scanf("%9s",c.memberID);
            for(i=0;i<n;i++) if(strcmp(a[i].memberID,c.memberID)==0) count++;
            if(count>=3) { puts("Error: member already has three books."); continue; }
            printf("Checkout date (day month year): ");
            scanf("%d%d%d",&c.checkoutTime.day,&c.checkoutTime.month,&c.checkoutTime.year);
            printf("Return period in days: "); scanf("%d",&c.returnDueDays);
            if(c.returnDueDays<0||c.checkoutTime.month<1||c.checkoutTime.month>12||
               c.checkoutTime.day<1||c.checkoutTime.day>daysInMonth(c.checkoutTime.month,c.checkoutTime.year)) {
                puts("Invalid date or return period."); continue;
            }
            calculateDueDate(&c);
            tmp=realloc(a,(n+1)*sizeof *a); if(!tmp) { puts("Allocation failed."); continue; }
            a=tmp; a[n++]=c;
        } else if(choice==2) {
            char title[60],id[10]; int found=0;
            printf("Member ID: "); scanf("%9s",id);
            printf("Book title: "); scanf(" %59[^\n]",title);
            for(i=0;i<n;i++) if(strcmp(a[i].memberID,id)==0&&strcmp(a[i].bookTitle,title)==0) { found=1; break; }
            if(!found) puts("Checkout not found.");
            else { for(j=i;j<n-1;j++) a[j]=a[j+1]; n--; if(n==0){free(a);a=NULL;} else {tmp=realloc(a,n*sizeof *a);if(tmp)a=tmp;} }
        } else if(choice==3) {
            Date today; int td;
            printf("Today's date (day month year): "); scanf("%d%d%d",&today.day,&today.month,&today.year);
            td=dateToDays(today);
            for(i=0;i<n;i++) {
                int late=td-dateToDays(a[i].dueDate);
                if(late>0) printf("%s (%s): %d days late, fine Rs. %d\n",a[i].bookTitle,a[i].memberID,late,late*20);
            }
        } else if(choice==4) {
            for(i=0;i<n;i++) printf("%-30s %-10s %02d-%02d-%04d\n",a[i].bookTitle,a[i].memberID,
                a[i].dueDate.day,a[i].dueDate.month,a[i].dueDate.year);
            for(i=0;i<n;i++) {
                int count=0,seen=0;
                for(j=0;j<i;j++) if(strcmp(a[i].memberID,a[j].memberID)==0) seen=1;
                if(!seen) { for(j=0;j<n;j++) if(strcmp(a[i].memberID,a[j].memberID)==0) count++;
                    printf("Member %s currently has %d book(s).\n",a[i].memberID,count); }
            }
        }
    } while(choice!=0);
    free(a);
    return 0;
}
