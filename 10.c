#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct { int month,year; } Date;
typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int sameName(const char *a,const char *b) {
    while(*a&&*b){if(tolower((unsigned char)*a)!=tolower((unsigned char)*b))return 0;a++;b++;}
    return *a==*b;
}
int monthIndex(Date d){return d.year*12+d.month;}
void displayMedicine(Medicine *m) {
    printf("%-25s Qty:%-5d Price:Rs.%-8.2f Reorder:%-5d Expiry:%02d/%04d\n",
        m->medicineName,m->quantityAvailable,m->unitPrice,m->reorderLevel,m->expiry.month,m->expiry.year);
}
int main(void) {
    Medicine *a=NULL,*tmp;
    int n=0,choice,i,j,currentMonth,currentYear;
    do {
        printf("\n1 Add 2 Remove 3 Sell 4 Restock 5 Search 6 Report 0 Exit\nChoice: ");
        scanf("%d",&choice);
        if(choice==1) {
            Medicine m;
            printf("Medicine name: ");scanf(" %39[^\n]",m.medicineName);
            for(i=0;i<n;i++)if(sameName(a[i].medicineName,m.medicineName))break;
            if(i<n){puts("Duplicate medicine name rejected.");continue;}
            printf("Quantity, unit price, reorder level, expiry month and year: ");
            scanf("%d%f%d%d%d",&m.quantityAvailable,&m.unitPrice,&m.reorderLevel,&m.expiry.month,&m.expiry.year);
            if(m.quantityAvailable<0||m.unitPrice<0||m.reorderLevel<0||m.expiry.month<1||m.expiry.month>12){puts("Invalid values.");continue;}
            tmp=realloc(a,(n+1)*sizeof *a);if(!tmp){puts("Allocation failed.");continue;}a=tmp;a[n++]=m;
        } else if(choice==2) {
            char name[40];printf("Name to remove: ");scanf(" %39[^\n]",name);
            for(i=0;i<n;i++)if(sameName(a[i].medicineName,name))break;
            if(i==n)puts("Medicine not found.");
            else{for(j=i;j<n-1;j++)a[j]=a[j+1];n--;if(n==0){free(a);a=NULL;}else{tmp=realloc(a,n*sizeof *a);if(tmp)a=tmp;}}
        } else if(choice==3) {
            char name[40];int qty;printf("Medicine to sell: ");scanf(" %39[^\n]",name);
            for(i=0;i<n;i++)if(sameName(a[i].medicineName,name))break;
            if(i==n)puts("Medicine not found.");
            else{printf("Quantity to sell: ");scanf("%d",&qty);
                if(qty<=0||qty>a[i].quantityAvailable)puts("Sale rejected: insufficient stock or invalid quantity.");
                else{a[i].quantityAvailable-=qty;printf("Bill: Rs. %.2f\n",qty*a[i].unitPrice);}}
        } else if(choice==4) {
            char name[40];int qty;printf("Medicine to restock: ");scanf(" %39[^\n]",name);
            for(i=0;i<n;i++)if(sameName(a[i].medicineName,name))break;
            if(i==n)puts("Medicine not found.");
            else{printf("Quantity to add: ");scanf("%d",&qty);if(qty>0)a[i].quantityAvailable+=qty;else puts("Invalid quantity.");}
        } else if(choice==5) {
            char name[40];printf("Medicine to search: ");scanf(" %39[^\n]",name);
            for(i=0;i<n;i++)if(sameName(a[i].medicineName,name))break;
            if(i==n)puts("Medicine not found.");else displayMedicine(&a[i]);
        } else if(choice==6) {
            float total=0;int best=-1;
            printf("Current month and year: ");scanf("%d%d",&currentMonth,&currentYear);
            for(i=0;i<n;i++){
                float value=a[i].quantityAvailable*a[i].unitPrice;total+=value;
                if(best<0||value>a[best].quantityAvailable*a[best].unitPrice)best=i;
                if(a[i].quantityAvailable<a[i].reorderLevel)printf("LOW STOCK: %s\n",a[i].medicineName);
                int diff=monthIndex(a[i].expiry)-monthIndex((Date){currentMonth,currentYear});
                if(diff<0)printf("EXPIRED: %s\n",a[i].medicineName);
                else if(diff<=3)printf("EXPIRING WITHIN 3 MONTHS: %s\n",a[i].medicineName);
            }
            printf("Total inventory value: Rs. %.2f\n",total);
            if(best>=0)printf("Highest stock value: %s (Rs. %.2f)\n",a[best].medicineName,
                a[best].quantityAvailable*a[best].unitPrice);
            for(i=0;i<n;i++)displayMedicine(&a[i]);
        }
    } while(choice!=0);
    puts("\nFinal inventory:");
    for(i=0;i<n;i++)displayMedicine(&a[i]);
    free(a);
    return 0;
}
