#include <stdio.h>

typedef struct { char street[40], city[30], postalCode[10]; } Address;
typedef struct { int hour, minute, second; } TimeStamp;
typedef struct {
    
    int orderID;
    char customerName[30];
    Address address;
    TimeStamp orderTime, deliveryTime;
    char pizzaSize;
    float price;
} PizzaOrder;

void swapOrders(PizzaOrder *a, PizzaOrder *b) {
    PizzaOrder t = *a; *a = *b; *b = t;
}
int seconds(TimeStamp t) { return t.hour * 3600 + t.minute * 60 + t.second; }

void printComparison(PizzaOrder *a, PizzaOrder *b) {
    printf("\n%-18s | %-18s\n", a->customerName, b->customerName);
    printf("Order IDs: %-10d | %d\n", a->orderID, b->orderID);
    printf("Cities:    %-10s | %s\n", a->address.city, b->address.city);
    printf("Prices:    Rs.%-7.2f | Rs.%.2f\n", a->price, b->price);
    printf("Pizza:     %-10c | %c\n", a->pizzaSize, b->pizzaSize);
}

void readOrder(PizzaOrder *o) {
    printf("Order ID: "); scanf("%d", &o->orderID);
    printf("Customer name: "); scanf(" %29[^\n]", o->customerName);
    printf("Street: "); scanf(" %39[^\n]", o->address.street);
    printf("City: "); scanf(" %29[^\n]", o->address.city);
    printf("Postal code: "); scanf("%9s", o->address.postalCode);
    printf("Order time (hour minute second): ");
    scanf("%d%d%d", &o->orderTime.hour, &o->orderTime.minute, &o->orderTime.second);
    printf("Pizza size (S/M/L): "); scanf(" %c", &o->pizzaSize);
    printf("Price: "); scanf("%f", &o->price);
}

int main(void) {
    PizzaOrder a, b;
    PizzaOrder *orders[2] = {&a, &b};
    int i, j, valid, add;
    readOrder(&a); readOrder(&b);

    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 2; j++) {
            int k = 0, cmp = 0;
            while (a.address.city[k] && b.address.city[k] &&
                   a.address.city[k] == b.address.city[k]) k++;
            cmp = (unsigned char)a.address.city[k] - (unsigned char)b.address.city[k];
            printf("Alphabetically first city: %s\n",
                   cmp <= 0 ? a.address.city : b.address.city);
        }
    }

    for (i = 0; i < 2; i++) {
        int k = 0;
        valid = 1;
        while (orders[i]->address.postalCode[k]) {
            if (orders[i]->address.postalCode[k] < '0' ||
                orders[i]->address.postalCode[k] > '9') valid = 0;
            k++;
        }
        if (!valid) printf("Postal code for %s: Invalid\n", orders[i]->customerName);
        else printf("Postal code for %s: Valid\n", orders[i]->customerName);
    }

    if (seconds(a.orderTime) < seconds(b.orderTime)) puts("First order was placed earlier: order A");
    else if (seconds(b.orderTime) < seconds(a.orderTime)) puts("First order was placed earlier: order B");
    else puts("Both orders were placed at the same time.");

    printf("Before swap: %s | %s\n", a.customerName, b.customerName);
    swapOrders(&a, &b);
    printf("After swap:  %s | %s\n", a.customerName, b.customerName);

    do {
        printf("Minutes to add (1-120): ");
        scanf("%d", &add);
    } while (add < 1 || add > 120);

    for (i = 0; i < 2; i++) {
        int total = seconds(orders[i]->orderTime) / 60 + add;
        orders[i]->deliveryTime.hour = (total / 60) % 24;
        orders[i]->deliveryTime.minute = total % 60;
        orders[i]->deliveryTime.second = orders[i]->orderTime.second;
        if (total / 60 >= 24) puts("Next day delivery");
    }

    printComparison(&a, &b);
    if (a.price > b.price) printf("Order %d costs Rs. %.2f more.\n", a.orderID, a.price-b.price);
    else if (b.price > a.price) printf("Order %d costs Rs. %.2f more.\n", b.orderID, b.price-a.price);
    else puts("Both orders have the same price.");
    return 0;
}
