#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>


int IfList(int *list);


void RemoveElement(int **list, int *capacity, int *size){
    int i;
    puts("Enter the index of the element which is to be deleted: ");
    scanf("%d",&i);
    if(i >= *size || i < 0){
        puts("Array index out of bounds.");
        return;
    }
    for(;i<(*size)-1;i++){
        (*list)[i]=(*list)[i+1];
    }
    (*size)--; 
    if(!(*size)){
        *list = NULL;
        *capacity = *size;
    }
    else if(*size <= *capacity/2){
        *list = realloc(*list,(*size)*sizeof(int));
        *capacity = *size;
    }
    puts("Element successfully removed.");
}


void menu(){
    printf("\nWhat operation would you like to perform\n");
    printf("1.Create list\n");
    printf("2.Insert element\n");
    printf("3.Access elements\n");
    printf("4.Remove element\n");
    printf("5.Shrink list\n");
    printf("6.Destroy list\n");
    printf("7.Exit \n");
}


void ShrinkList(int **list, int *capacity, int *size){
    int count;
    puts("By how many elements should the list shrink: ");
    scanf("%d",&count);
    if(count > *size || count <= 0){
        printf("You can shrink the list by %d elements.",*size);
        return;
    }
    if(count == *size){
        *list = NULL;
        *size = 0;
        *capacity = 0;
    }
    else{   
        *list = realloc(*list, (*size-count)*sizeof(int));
        *size -= count;
        *capacity = *size;
    } 
    puts("List successfully shrunk.");
}


int* CreateList(int n){
    if(!n){
        puts("Size of list cannot be zero.");
        return NULL;
    }
    int *list = (int*) calloc(n, sizeof(int));
    if(!list){
        puts("Calloc failed, could not create list, NULL returned.");
        return NULL;
    }
    puts("List created and initialised to zero.");
    return list;
}


void InsertElement(int **list, int *capacity, int *size){
    if(!IfList(*list)){
        return;
    }
    if(*capacity==*size){
        *list = realloc(*list, (*capacity)*2*sizeof(int));
        *capacity *= 2;
    }
    int var;
    puts("Enter the value to be inserted: ");
    scanf("%d",&var);
    (*list)[*size]=var;
    (*size)++;
    puts("Element inserted.");
}


bool IfList(int *list){
    if(!list){
        puts("The list does not exist.");
        return false;
    }
    return true;
}


int main(void){
    int *list = NULL;
    int capacity = 0;
    int size = 0; 
    printf("Welcome to my dynamic array project!\n");
    while(true){
        menu();
        printf("\nEnter you choice: ");
        int choice; 
        scanf("%d",&choice);
        switch (choice){
            case 1:
                if(list){
                    puts("List already exists, delete it before creating a new list.");
                    break;
                }
                printf("Enter the size of the list: ");
                scanf("%d",&capacity);
                list = CreateList(capacity);
                break;
            case 2:
                InsertElement(&list, &capacity, &size);
                break;
            case 3:
                if(!IfList(list)){
                    break;
                }
                int index;
                puts("Enter the index which you want to access: ");
                scanf("%d", &index);
                if(index >= capacity || index < 0){
                    puts("Array index out of bounds.");
                    break;
                }
                printf("The value at index %d is %d.",index,list[index]);
                break;
            case 4:
                if(!IfList(list)){
                    break;
                }
                RemoveElement(&list, &capacity, &size);
                break;
            case 5:
                if(!IfList(list)){  
                    break;
                }
                ShrinkList(&list, &capacity, &size);
                break;
            case 6:
                if(!IfList(list)){
                    break;
                }
                free(list);
                list = NULL;
                break;
            case 7:
                goto exit;
            default:
                puts("Enter a valid choice (1-7) ");
                break;
        }
    }
    exit:
    puts("Thank you for using my program");
    puts("Made by the Kommissioner/kris-kros-ktrl");
    free(list);
    list = NULL;
}
