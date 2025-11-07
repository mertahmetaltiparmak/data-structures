#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} Node;

Node *addhead(Node *head, int key) {
    Node *temp = (Node *)malloc(sizeof(Node));
    temp->data = key;

    if (head == NULL) {
        head = temp;          
        head->next = head;    
    }
    else {
        Node *last = head;
        while (last->next != head) { 
            last = last->next;
        }
        
        temp->next = head;     
        last->next = temp;     
        head = temp;           
    }
    return head;
}

Node *addlast(Node *head, int key) {
    Node *temp = (Node *)malloc(sizeof(Node));
    temp->data = key;

    if (head == NULL) {
        head = temp;
        head->next = head; 
    }
    else {
        Node *last = head;
        while (last->next != head) { 
            last = last->next;
        }

        temp->next = head;     
        last->next = temp;     
    }
    return head;
}

void print(Node *head) {
    if (head == NULL) {
        printf("Liste bos.\n");
        return;
    }

    Node *temp = head;
    printf("Head -> ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head); 
    
    printf("(Head)\n"); 
}

Node *delete(Node *head, int key) {
    if (head == NULL) {
        printf("Liste bos, silinecek eleman yok.\n");
        return NULL;
    }

    Node *temp = head;
    Node *prev = NULL; 

    if (head->data == key) {
        Node *last = head;
        while (last->next != head) { 
            last = last->next;
        }

        if (head->next == head) {
            free(head);
            return NULL; 
        }
        
        temp = head;            
        head = head->next;      
        last->next = head;      
        free(temp);             
        printf("%d degeri silindi.\n", key);
    }
    else {
        prev = head;
        while (prev->next != head && prev->next->data != key) {
            prev = prev->next;
        }
        
        if (prev->next->data == key) {
            temp = prev->next;            
            prev->next = temp->next;      
            free(temp);                   
            printf("%d degeri silindi.\n", key);
        }
        else {
            printf("%d degeri listede bulunamadi.\n", key);
        }
    }
    return head;
}

Node *destroy(Node *head) {
    if (head == NULL) {
        printf("Liste zaten bos.\n");
        return NULL;
    }

    Node *current = head;
    Node *temp;

    Node *last = head;
    while (last->next != head) {
        last = last->next;
    }
    last->next = NULL; 

    while (current != NULL) {
        temp = current;             
        current = current->next;    
        free(temp);                 
    }

    printf("Liste basariyla silindi.\n");
    return NULL; 
}

int count(Node *head) {
    if (head == NULL) {
        return 0;
    }

    int counter = 0;
    Node *temp = head;
    
    do {
        counter++;
        temp = temp->next;
    } while (temp != head); 

    return counter;
}

void listinfo(Node *head) {
    if (head == NULL) {
        printf("Liste bos.\n");
        return;
    }

    Node *temp = head;
    int i = 1;
    
    printf("--- LISTE DETAYLARI ---\n");
    do {
        printf("%d. Dugum Adresi: %p\n", i, temp);
        printf("   Veri: %d\n", temp->data);
        printf("   Next Adresi: %p %s\n\n", temp->next, (temp->next == head ? "<- (Head'e bagli)" : ""));
        temp = temp->next;
        i++;
    } while (temp != head);
    printf("--- DETAY SONU ---\n");
}

void locate(Node *head, int key) {
    if (head == NULL) {
        printf("Liste bos.\n");
        return;
    }

    Node *temp = head;
    int index = 1; 

    do {
        if (temp->data == key) { 
            printf("%d degeri %d. dugumde bulundu (Adres: %p).\n", key, index, temp);
            return;
        }
        temp = temp->next;
        index++;
    } while (temp != head); 

    printf("%d degeri listede bulunamadi.\n", key);
}

int main() {
    int secim, data;
    Node *head = NULL; 

    while (1) { 
        printf("\n--- TEK BAGLI DAIRESEL LISTE YONETIMI ---\n");
        printf("1. Listenin Basina Eleman Ekle\n");
        printf("2. Listenin Sonuna Eleman Ekle\n");
        printf("3. Listeyi Gorme (Sadece Veriler)\n");
        printf("4. Listeden Degere Gore Dugum Silme\n");
        printf("5. Listenin Tamamini Sil (Destroy)\n");
        printf("6. Listedeki Eleman Sayisi\n");
        printf("7. Listenin Tum Eleman Bilgileri (Detayli)\n");
        printf("8. Listede Deger Arama (Locate)\n");
        printf("9. Programdan Cikma\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                printf("Basa eklenecek degeri giriniz: ");
                scanf("%d", &data);
                head = addhead(head, data);
                print(head); 
                break;
            case 2:
                printf("Sona eklenecek degeri giriniz: ");
                scanf("%d", &data);
                head = addlast(head, data);
                print(head); 
                break;
            case 3:
                print(head);
                break;
            case 4:
                printf("Silmek istediginiz degeri giriniz: ");
                scanf("%d", &data);
                head = delete(head, data);
                print(head); 
                break;
            case 5:
                head = destroy(head);
                print(head); 
                break;
            case 6:
                printf("Listede %d eleman vardir.\n", count(head));
                break;
            case 7:
                listinfo(head);
                break;
            case 8:
                printf("Aramak istediginiz degeri giriniz: ");
                scanf("%d", &data);
                locate(head, data);
                break;
            case 9:
                printf("Programdan cikiliyor...\n");
                destroy(head); 
                exit(0);
            default:
                printf("Yanlis secim! Lutfen 1-9 arasi bir deger giriniz.\n");
        }
    }
    return 0;
}