#include <stdio.h>
#include <stdbool.h>

/*
 * Smart Vending Machine
 * Educational FSM example
 *
 * This is a software model for learning purposes.
 * It is not connected to real hardware.
 */

typedef enum
{
    IDLE,
    PAYMENT,
    VALIDATION,
    DISPENSING,
    REFUND,
    ERROR
} State;

typedef struct
{
    State currentState;
    int paidAmount;
    int productPrice;
    int stockCount;
} VendingMachine;

void initialize(VendingMachine *machine)
{
    machine->currentState = IDLE;
    machine->paidAmount = 0;
    machine->productPrice = 50;
    machine->stockCount = 5;
}

void runMachine(VendingMachine *machine)
{
    switch (machine->currentState)
    {
        case IDLE:
            printf("Select a product.\n");
            machine->currentState = PAYMENT;
            break;

        case PAYMENT:
            machine->paidAmount += 50;
            printf("Payment received: %d\n", machine->paidAmount);
            machine->currentState = VALIDATION;
            break;

        case VALIDATION:
            if (machine->paidAmount >= machine->productPrice &&
                machine->stockCount > 0)
            {
                machine->currentState = DISPENSING;
            }
            else
            {
                machine->currentState = REFUND;
            }
            break;

        case DISPENSING:
            printf("Product dispensed successfully.\n");
            machine->stockCount--;
            machine->paidAmount = 0;
            machine->currentState = IDLE;
            break;

        case REFUND:
            printf("Refund: %d\n", machine->paidAmount);
            machine->paidAmount = 0;
            machine->currentState = IDLE;
            break;

        case ERROR:
            printf("System error.\n");
            machine->currentState = REFUND;
            break;
    }
}

int main(void)
{
    VendingMachine machine;

    initialize(&machine);

    for (int i = 0; i < 5; i++)
    {
        runMachine(&machine);
    }

    return 0;
}
