#include <stdio.h>

typedef struct {
    char customerName[30];
    int cardNumber, cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {
    printf("\n============================\n");
    printf("      BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name : %s\nCard # : %d\nCups : %d\nSpent : Rs. %.2f\n",
           c.customerName, c.cardNumber, c.cupsBought, c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    if (cups > 0 && pricePerCup >= 0) {
        c->cupsBought += cups;
        c->totalSpent += cups * pricePerCup;
    }
}

int main(void) {
    LoyaltyCard cards[2];
    int i, bonus;

    for (i = 0; i < 2; i++) {
        printf("\nCustomer %d name: ", i + 1);
        scanf(" %29[^\n]", cards[i].customerName);
        printf("Card number: "); scanf("%d", &cards[i].cardNumber);
        printf("Cups bought: "); scanf("%d", &cards[i].cupsBought);
        printf("Total spent: "); scanf("%f", &cards[i].totalSpent);
    }

    if (cards[0].cupsBought > cards[1].cupsBought)
        printf("%s bought more cups.\n", cards[0].customerName);
    else if (cards[1].cupsBought > cards[0].cupsBought)
        printf("%s bought more cups.\n", cards[1].customerName);
    else printf("Both customers bought the same number of cups.\n");

    for (i = 0; i < 2; i++) {
        printCard(cards[i]);
        printf("Average spent per cup: Rs. %.2f\n",
               cards[i].cupsBought ? cards[i].totalSpent / cards[i].cupsBought : 0.0f);

        switch (cards[i].cupsBought / 10) {
            case 0: printf("Tier: Bronze\n"); break;
            case 1: case 2: printf("Tier: Silver\n"); break;
            case 3: case 4: printf("Tier: Gold\n"); break;
            default: printf("Tier: Platinum\n");
        }
    }

    for (i = 0; i < 2; i++) {
        int cups;
        float price;
        printf("\nAdditional paid cups for %s: ", cards[i].customerName);
        scanf("%d", &cups);
        printf("Price per cup: "); scanf("%f", &price);
        addCups(&cards[i], cups, price);

        bonus = 0;
        {
            int nextMilestone = 10;
            while (cards[i].cupsBought >= nextMilestone) {
                bonus++;
                nextMilestone += 10;
            }
        }
        cards[i].cupsBought += bonus; 
        printf("Bonus cups added: %d\n", bonus);
    }

    puts("\nUpdated cards:");
    printCard(cards[0]);
    printCard(cards[1]);
    return 0;
}
