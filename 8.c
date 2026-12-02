#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char customerName[50],carType,unit;
    int duration;
    float totalCost,discount,tax;
} Rental;

int main(void) {
    Rental *a=NULL,*tmp;
    int n=0,choice,i,eco=5,sed=5,lux=3;
    float totalRevenue=0,totalHours=0,revenue[3]={0,0,0};
    do {
        printf("\n1 Add rental 2 Daily summary 3 Invoices 0 Exit\nChoice: ");
        scanf("%d",&choice);
        if(choice==1) {
            Rental r; float hours,rate,base;
            printf("Customer: "); scanf(" %49[^\n]",r.customerName);
            printf("Car type E/S/L: "); scanf(" %c",&r.carType);
            printf("Duration and unit H(hours)/D(days): "); scanf("%d %c",&r.duration,&r.unit);
            if(r.duration<=0) { puts("Duration must be positive."); continue; }
            if(r.unit=='D'||r.unit=='d') hours=r.duration*24.0f;
            else if(r.unit=='H'||r.unit=='h') hours=(float)r.duration;
            else { puts("Invalid unit."); continue; }
            if(r.carType=='E'||r.carType=='e') { if(eco==0){puts("No economy car available.");continue;} eco--; rate= r.unit=='D'||r.unit=='d'?8000:500; i=0; }
            else if(r.carType=='S'||r.carType=='s') { if(sed==0){puts("No sedan available.");continue;} sed--; rate=r.unit=='D'||r.unit=='d'?12000:750; i=1; }
            else if(r.carType=='L'||r.carType=='l') { if(lux==0){puts("No luxury car available.");continue;} lux--; rate=r.unit=='D'||r.unit=='d'?20000:1200; i=2; }
            else { puts("Invalid car type."); continue; }
            base=r.duration*rate;
            r.discount=hours>168?base*.10f:hours>72?base*.05f:0;
            r.tax=(base-r.discount)*.16f;
            r.totalCost=base-r.discount+r.tax;
            tmp=realloc(a,(n+1)*sizeof *a); if(!tmp){puts("Allocation failed.");continue;} a=tmp;a[n++]=r;
            totalHours+=hours; totalRevenue+=r.totalCost; revenue[i]+=r.totalCost;
            printf("Invoice: Base %.2f, Discount %.2f, Tax %.2f, Total %.2f\n",base,r.discount,r.tax,r.totalCost);
        } else if(choice==2) {
            float maxH=-1; int best=-1;
            printf("Rentals: %d, Total hours: %.2f, Revenue: Rs. %.2f\n",n,totalHours,totalRevenue);
            printf("Average duration: %.2f hours\n",n?totalHours/n:0);
            printf("Economy revenue: %.2f, Sedan: %.2f, Luxury: %.2f\n",revenue[0],revenue[1],revenue[2]);
            for(i=0;i<n;i++) {
                float h=(a[i].unit=='D'||a[i].unit=='d')?a[i].duration*24.0f:a[i].duration;
                if(h>maxH){maxH=h;best=i;}
            }
            if(best>=0) printf("Longest rental: %s (%.2f hours)\n",a[best].customerName,maxH);
        } else if(choice==3) {
            for(i=0;i<n;i++) printf("%s | %c | %d %c | Discount %.2f | Tax %.2f | Total Rs. %.2f\n",
                a[i].customerName,a[i].carType,a[i].duration,a[i].unit,a[i].discount,a[i].tax,a[i].totalCost);
        }
    } while(choice!=0);
    free(a);
    return 0;
}
