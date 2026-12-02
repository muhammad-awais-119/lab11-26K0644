#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[30];
    char classType;
    int health, attack, defense, speed;
    float powerScore;
} Character;

int sameName(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == *b;
}
void printRoster(Character *arr, int n) {
    int i;
    printf("\n%-20s %-7s %-5s %-5s %-5s %-5s %-10s\n",
           "Name","Class","HP","ATK","DEF","SPD","Power");
    for (i=0;i<n;i++)
        printf("%-20s %-7c %-5d %-5d %-5d %-5d %-10.2f\n",
               arr[i].name,arr[i].classType,arr[i].health,arr[i].attack,
               arr[i].defense,arr[i].speed,arr[i].powerScore);
}
void printCharacterCard(Character *c) {
    printf("\n====== CHARACTER CARD ======\n%s\nClass: %c\nHP: %d\nAttack: %d\nDefense: %d\nSpeed: %d\nPower: %.2f\n",
           c->name,c->classType,c->health,c->attack,c->defense,c->speed,c->powerScore);
}
int main(void) {
    int n,i,j,war=0,mage=0,arch=0,best=0;
    printf("Number of characters: "); scanf("%d",&n);
    if(n<=0) return 1;
    Character arr[n];

    for(i=0;i<n;i++) {
        do {
            printf("Character %d name: ",i+1); scanf(" %29[^\n]",arr[i].name);
            for(j=0;j<i;j++) if(sameName(arr[i].name,arr[j].name)) break;
            if(j<i) puts("Duplicate name. Enter another.");
        } while(j<i);
        printf("Class (W/M/A): "); scanf(" %c",&arr[i].classType);
        do { printf("Health (100-1000): "); scanf("%d",&arr[i].health); } while(arr[i].health<100||arr[i].health>1000);
        do { printf("Attack (10-100): "); scanf("%d",&arr[i].attack); } while(arr[i].attack<10||arr[i].attack>100);
        do { printf("Defense (10-100): "); scanf("%d",&arr[i].defense); } while(arr[i].defense<10||arr[i].defense>100);
        do { printf("Speed (10-100): "); scanf("%d",&arr[i].speed); } while(arr[i].speed<10||arr[i].speed>100);
        arr[i].powerScore=arr[i].health*.3f+arr[i].attack*.3f+arr[i].defense*.2f+arr[i].speed*.2f;
    }
    i=0;
    while(i<n) { if(arr[i].powerScore>arr[best].powerScore) best=i; i++; }
    for(i=0;i<n;i++) {
        if(arr[i].classType=='W'||arr[i].classType=='w') war++;
        else if(arr[i].classType=='M'||arr[i].classType=='m') mage++;
        else if(arr[i].classType=='A'||arr[i].classType=='a') arch++;
        if(arr[i].powerScore>700 && arr[i].attack>80)
            printf("WARNING: %s is overpowered!\n",arr[i].name);
    }
    printf("Warriors: %d, Mages: %d, Archers: %d\n",war,mage,arch);
    printRoster(arr,n);
    printf("Highest power score: %s (%.2f)\n",arr[best].name,arr[best].powerScore);
    printCharacterCard(&arr[best]);
    return 0;
}
