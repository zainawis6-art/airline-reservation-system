#include <stdio.h>
#include <string.h>

struct Passenger {
    char name[50];
    int age;
    char passport[20];
    float baggageWeight;
    int seatNo;
    char classType[20];
    float totalPrice;
    int deleted; // mark if deleted
};

int main() {
    struct Passenger passengers[100];
    int count = 0;
    int choice, flightChoice, seatNo;
    float basePrice, extraFee, totalPrice, paid;
    int paymentMethod;

    do {
        printf("\n AIRLINE RESERVATION SYSTEM \n");
        printf("1. Book Flight\n");
        printf("2. Our Trips\n");
        printf("3. Edit Reservation\n");
        printf("4. Delete Passenger\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            struct Passenger p;
            printf("\nEnter Passenger Name: ");
            scanf(" %[^\n]", p.name);

            printf("Enter Age: ");
            scanf("%d", &p.age);

            printf("Enter Passport Number: ");
            scanf("%s", p.passport);

            printf("\nAvailable Flights:\n");
            printf("1. Cairo → Dubai (5000 EGP)\n");
            printf("2. Cairo → London (8000 EGP)\n");
            printf("3. Cairo → Paris (7500 EGP)\n");
            printf("4. Cairo → Syria (10500 EGP)\n");
            printf("5. Cairo → Sudan (9500 EGP)\n");
            printf("Choose flight: ");
            scanf("%d", &flightChoice);
//reserve flight 
            if (flightChoice == 1) basePrice = 5000;
            else if (flightChoice == 2) basePrice = 8000;
            else if (flightChoice == 3) basePrice = 7500;
            else if (flightChoice == 4) basePrice = 10500;
            else if (flightChoice == 5) basePrice = 9500;
            else { printf("Invalid flight choice!\n"); }

            printf("\nBusiness Class: Seats 1–50 (+30%%)\n");
            printf("Economy Class : Seats 51–150\n");
            printf("Choose seat number: ");
            scanf("%d", &seatNo);

            if (seatNo < 1 || seatNo > 150) { printf("Invalid seat!\n"); }

            p.seatNo = seatNo;
            if (seatNo <= 50) { strcpy(p.classType, "Business"); basePrice *= 1.3; }
            else strcpy(p.classType, "Economy");

            printf("\nEnter baggage weight (kg): ");
            scanf("%f", &p.baggageWeight);

            extraFee = (p.baggageWeight > 23) ? (p.baggageWeight - 23) * 50 : 0;
            totalPrice = basePrice + extraFee;
            p.totalPrice = totalPrice;

            printf("\nTotal Ticket Price: %.2f EGP\n", totalPrice);
            printf("Payment Method (1.Card 2.Cash 3.Paypal): ");
            scanf("%d", &paymentMethod);

            printf("Enter paid amount: ");
            scanf("%f", &paid);

            if (paid < totalPrice) { printf("❌ Payment failed!\n"); }
            printf("✅ Payment successful. Change: %.2f EGP\n", paid - totalPrice);

            p.deleted = 0;
            passengers[count++] = p;

            printf("\nTICKET DETAILS\n");
            printf("Name: %s\nAge: %d\nPassport: %s\nClass: %s\nSeat: %d\nBaggage: %.2f kg\nTotal Paid: %.2f EGP\n",
                   p.name, p.age, p.passport, p.classType, p.seatNo, p.baggageWeight, p.totalPrice);
        }
        //our trips 
        else if (choice == 2) {
            printf("Our Trips:\n");
            printf("Cairo → Dubai (5000)\nCairo → Paris (7500)\nCairo → Syria (10500)\nCairo → Sudan (9500)\nCairo → London (8000)\n");
        }
        // edit reservations 
       else if (choice == 3) {
    char passport[20];
    printf("Enter passport number to edit: ");
    scanf("%s", passport);

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (!passengers[i].deleted &&
            strcmp(passport, passengers[i].passport) == 0) {

            found = 1;
            printf("Editing reservation for %s\n", passengers[i].name);

            printf("Enter new name: ");
            scanf(" %[^\n]", passengers[i].name);

            printf("Enter new age: ");
            scanf("%d", &passengers[i].age);

            printf("Enter new baggage weight: ");
            scanf("%f", &passengers[i].baggageWeight);

            printf("Updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Passenger not found!\n");
}
        //delete reservation
        else if (choice == 4) {
            char passport[20];
            printf("Enter passport number to delete: ");
            scanf("%s", passport);
            int found = 0;
            for (int i = 0; i < count; i++) {
                if (!passengers[i].deleted && strcmp(passport, passengers[i].passport) == 0) {
                    passengers[i].deleted = 1;
                    found = 1;
                    printf("Passenger deleted successfully!\n");
                }
            }
            if (!found) printf("Passenger not found!\n");
        }
        else if (choice == 5) {
            printf("\nThank you for using the system.\n");
        }
        else {
            printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}