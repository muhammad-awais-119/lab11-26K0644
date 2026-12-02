#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn, level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    d->isOn = !d->isOn;
    d->level = d->isOn ? 3 : 0;
}
void setLevel(Device *d, int newLevel) {
    if(newLevel<0||newLevel>5) puts("Invalid level (0-5).");
    else if(!d->isOn) puts("Turn the device ON first.");
    else d->level=newLevel;
}
float calculatePowerUsage(Device *d,float hours) {
    return d->isOn ? d->powerRating*hours*(d->level/5.0f) : 0.0f;
}
void updateHours(Device *d,float hours) { if(d->isOn && hours>0) d->hoursUsed+=hours; }
void printDeviceStatus(Device *d) {
    const char *type = d->deviceType=='L'?"Light":d->deviceType=='F'?"Fan":"AC";
    printf("%s [%s] : %s (Level %d) : %.2fW : %.2f hrs\n",
           d->deviceName,type,d->isOn?"ON":"OFF",d->level,d->powerRating,d->hoursUsed);
}
void masterOff(Device *devices,int n) {
    Device *ptr;
    for(ptr=devices;ptr<devices+n;ptr++) { ptr->isOn=0; ptr->level=0; }
}
int main(void) {
    int n,i,on=0,best=0;
    float totalWh=0, hours;
    printf("Number of devices: "); scanf("%d",&n);
    if(n<=0) return 1;
    Device *devices=malloc(n*sizeof *devices);
    if(!devices) return 1;
    for(i=0;i<n;i++) {
        printf("Device name: "); scanf(" %29[^\n]",devices[i].deviceName);
        printf("Type L/F/C, watts, ON(1)/OFF(0), level(0-5), hours used: ");
        scanf(" %c %f %d %d %f",&devices[i].deviceType,&devices[i].powerRating,
              &devices[i].isOn,&devices[i].level,&devices[i].hoursUsed);
        if(!devices[i].isOn) devices[i].level=0;
        printf("Additional hours to calculate: "); scanf("%f",&hours);
        updateHours(&devices[i],hours);
    }
    for(i=0;i<n;i++) {
        Device *ptr=&devices[i];
        if(ptr->isOn) on++;
        float usage=calculatePowerUsage(ptr,ptr->hoursUsed);
        totalWh+=usage;
        if(i==0 || usage>calculatePowerUsage(&devices[best],devices[best].hoursUsed)) best=i;
        printDeviceStatus(ptr);
    }
    printf("Devices ON: %d\nTotal energy: %.3f kWh\n",on,totalWh/1000.0f);
    if(n>0) printf("Highest power consumer: %s\n",devices[best].deviceName);
    for(i=0;i<n;i++) if(devices[i].hoursUsed>8)
        printf("WARNING: %s used more than 8 hours.\n",devices[i].deviceName);
    printf("Daily energy cost: Rs. %.2f\n",(totalWh/1000.0f)*15.0f);
    masterOff(devices,n);
    puts("All devices have been turned OFF.");
    free(devices);
    return 0;
}
