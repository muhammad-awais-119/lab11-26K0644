#include <stdio.h>
#include <stdlib.h>

typedef struct { int gateID,entries,exits,isOpen; } Gate;
int main(void) {
    Gate *g=NULL,*tmp;
    int n=0,i,j,choice,capacity,inside,allEntries,allExits;
    printf("Maximum venue capacity: "); scanf("%d",&capacity);
    printf("Initial number of gates: "); scanf("%d",&n);
    if(capacity<=0||n<0) return 1;
    if(n>0) { g=calloc(n,sizeof *g); if(!g)return 1; }
    for(i=0;i<n;i++){g[i].gateID=i+1;g[i].isOpen=1;}
    do {
        printf("\n1 Add gate 2 Record entry 3 Record exit 4 Close gate 5 Report/sort 0 Exit\nChoice: ");
        scanf("%d",&choice);
        if(choice==1) {
            tmp=realloc(g,(n+1)*sizeof *g); if(!tmp){puts("Allocation failed.");continue;}
            g=tmp;g[n].gateID=n+1;g[n].entries=g[n].exits=0;g[n].isOpen=1;n++;
        } else if(choice==2) {
            int id,count; printf("Gate ID and number entering: ");scanf("%d%d",&id,&count);
            for(i=0;i<n&&g[i].gateID!=id;i++);
            inside=0;for(j=0;j<n;j++)inside+=g[j].entries-g[j].exits;
            if(i==n||!g[i].isOpen) puts("Gate not found or closed.");
            else if(count<=0||inside+count>capacity) puts("Entry rejected: invalid count or capacity exceeded.");
            else {g[i].entries+=count;inside+=count;if(inside>=capacity*.9)puts("WARNING: venue has reached 90% capacity.");}
        } else if(choice==3) {
            int id,count;printf("Gate ID and number leaving: ");scanf("%d%d",&id,&count);
            for(i=0;i<n&&g[i].gateID!=id;i++);
            inside=0;for(j=0;j<n;j++)inside+=g[j].entries-g[j].exits;
            if(i==n||count<=0||count>inside||g[i].exits+count>g[i].entries) puts("Exit rejected.");
            else g[i].exits+=count;
        } else if(choice==4) {
            int id;printf("Gate ID to close: ");scanf("%d",&id);
            for(i=0;i<n&&g[i].gateID!=id;i++);
            if(i==n)puts("Gate not found.");else g[i].isOpen=0;
        } else if(choice==5) {
            allEntries=allExits=inside=0;
            for(i=0;i<n;i++){allEntries+=g[i].entries;allExits+=g[i].exits;}
            inside=allEntries-allExits;
            for(i=0;i<n-1;i++)for(j=0;j<n-i-1;j++)
                if(g[j].entries<g[j+1].entries){Gate t=g[j];g[j]=g[j+1];g[j+1]=t;}
            printf("Total entries: %d, total exits: %d, currently inside: %d / %d\n",allEntries,allExits,inside,capacity);
            for(i=0;i<n;i++)printf("Gate %d | %s | entries %d | exits %d | share %.2f%%\n",
                g[i].gateID,g[i].isOpen?"Open":"Closed",g[i].entries,g[i].exits,
                allEntries?100.0f*g[i].entries/allEntries:0.0f);
        }
    } while(choice!=0);
    free(g);
    return 0;
}
