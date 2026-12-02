#include <stdio.h>
#include <stdlib.h>

typedef struct { int hour,minute; float temperature; } Reading;
int validTime(int h,int m) { return h>=0&&h<=23&&m>=0&&m<=59; }
int minutes(Reading r) { return r.hour*60+r.minute; }
int main(void) {
    Reading *a=NULL,*tmp;
    int n=0,i,choice,hi=0,lo=0,highCount=0,lowCount=0,longest=0,current=0;
    float highT,lowT,sum=0,highLimit,lowLimit;
    printf("High alert threshold: "); scanf("%f",&highLimit);
    printf("Low alert threshold: "); scanf("%f",&lowLimit);
    printf("Initial number of readings: "); scanf("%d",&n);
    if(n<0) return 1;
    if(n>0) { a=malloc(n*sizeof *a); if(!a) return 1; }
    for(i=0;i<n;i++) {
        do {
            printf("Reading %d (hour minute temperature): ",i+1);
            scanf("%d%d%f",&a[i].hour,&a[i].minute,&a[i].temperature);
            if(!validTime(a[i].hour,a[i].minute) ||
               (i>0 && minutes(a[i])<minutes(a[i-1]))) puts("Invalid time or earlier than previous reading.");
        } while(!validTime(a[i].hour,a[i].minute) ||
                (i>0 && minutes(a[i])<minutes(a[i-1])));
    }
    do {
        printf("\n1 Append 2 Delete reading 3 Report 0 Exit\nChoice: ");
        scanf("%d",&choice);
        if(choice==1) {
            Reading r;
            do {
                printf("New reading (hour minute temperature): ");
                scanf("%d%d%f",&r.hour,&r.minute,&r.temperature);
                if(!validTime(r.hour,r.minute)||(n>0&&minutes(r)<minutes(a[n-1])))
                    puts("Invalid time or earlier than previous reading.");
            } while(!validTime(r.hour,r.minute)||(n>0&&minutes(r)<minutes(a[n-1])));
            tmp=realloc(a,(n+1)*sizeof *a); if(!tmp) { puts("Allocation failed."); continue; }
            a=tmp; a[n++]=r;
        } else if(choice==2) {
            int k,j; printf("Reading number to delete (1-%d): ",n); scanf("%d",&k);
            if(k<1||k>n) puts("Invalid reading number.");
            else {
                for(j=k-1;j<n-1;j++) a[j]=a[j+1];
                n--;
                if(n==0) { free(a); a=NULL; }
                else { tmp=realloc(a,n*sizeof *a); if(tmp) a=tmp; }
            }
        } else if(choice==3) {
            if(n==0) { puts("No readings."); continue; }
            hi=lo=0; highCount=lowCount=longest=current=0; sum=0;
            highT=lowT=a[0].temperature;
            for(i=0;i<n;i++) {
                sum+=a[i].temperature;
                if(a[i].temperature>highT) { highT=a[i].temperature;hi=i; }
                if(a[i].temperature<lowT) { lowT=a[i].temperature;lo=i; }
                if(a[i].temperature>highLimit) { highCount++; current++; if(current>longest) longest=current; }
                else current=0;
                if(a[i].temperature<lowLimit) lowCount++;
                if(i>0 && (a[i].temperature-a[i-1].temperature>5 || a[i-1].temperature-a[i].temperature>5))
                    printf("Sudden change between readings %d and %d.\n",i,i+1);
            }
            printf("Highest %.2f at %02d:%02d; lowest %.2f at %02d:%02d\n",
                   highT,a[hi].hour,a[hi].minute,lowT,a[lo].hour,a[lo].minute);
            printf("High alerts: %d, low alerts: %d, longest consecutive high-alert period: %d readings\n",
                   highCount,lowCount,longest);
            printf("Average: %.2f, range: %.2f\n",sum/n,highT-lowT);
            for(i=0;i<n;i++) printf("%02d:%02d  %.2f C\n",a[i].hour,a[i].minute,a[i].temperature);
        }
    } while(choice!=0);
    free(a);
    return 0;
}
