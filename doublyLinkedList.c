#include <stdio.h>
#include <stdlib.h>

// Definisi struktur Node
struct Node
{
    int data;
    struct Node *next;
    struct Node *prev;
};

// Membuat node baru
struct Node *createNode(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// INSERT FIRST (Tambah di Awal)
void insertFirst(struct Node **head_ref, int value)
{
    struct Node *newNode = createNode(value);

    // Hubungkan node baru ke head lama
    newNode->next = *head_ref;

    // Jika list tidak kosong
    if (*head_ref != NULL)
    {
        (*head_ref)->prev = newNode;
    }

    // Jadikan node baru sebagai head
    *head_ref = newNode;
}

// INSERT LAST (Tambah di Akhir)
void insertLast(struct Node **head_ref, int value)
{
    struct Node *newNode = createNode(value);

    // Jika list kosong
    if (*head_ref == NULL)
    {
        *head_ref = newNode;
        return;
    }

    // Cari node terakhir
    struct Node *temp = *head_ref;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    // Hubungkan node terakhir dengan node baru
    temp->next = newNode;
    newNode->prev = temp;
}

void insertAfter(struct Node **head_ref, int key, int value)
{
    struct Node *temp = *head_ref;

    // Cari node yang berisi key
    while (temp != NULL && temp->data != key)
    {
        temp = temp->next;
    }

    // Jika tidak ditemukan
    if (temp == NULL)
    {
        printf("Data %d tidak ditemukan!\n", key);
        return;
    }

    // Buat node baru
    struct Node *newNode = createNode(value);

    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL)
    {
        temp->next->prev = newNode;
    }

    temp->next = newNode;
}

// DELETION FIRST (Hapus Node di Awal)
void deleteFirst(struct Node **head_ref)
{
    // Jika list kosong
    if (*head_ref == NULL)
    {
        return;
    }

    // Pegang node pertama
    struct Node *temp = *head_ref;

    // Pindahkan head ke node kedua
    *head_ref = temp->next;

    // Jika list tidak kosong setelah dihapus
    if (*head_ref != NULL)
    {
        (*head_ref)->prev = NULL;
    }

    // Hancurkan node pertama
    free(temp);
}

// DELETION LAST (Hapus Node di Akhir)
void deleteLast(struct Node **head_ref)
{
    // Jika list kosong
    if (*head_ref == NULL)
    {
        return;
    }

    // Jika hanya ada satu node
    if ((*head_ref)->next == NULL)
    {
        free(*head_ref);
        *head_ref = NULL;
        return;
    }

    // Mencari node terakhir
    struct Node *temp = *head_ref;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    // Putuskan hubungan dengan node sebelumnya
    temp->prev->next = NULL;

    // Hapus node terakhir
    free(temp);
}

// DELETION
void deleteByKey(struct Node **head_ref, int key)
{
    if (*head_ref == NULL)
    {
        return;
    }

    // Cari node yang memiliki nilai key
    struct Node *temp = *head_ref;
    while (temp != NULL && temp->data != key)
    {
        temp = temp->next;
    }

    // Jika data tidak ditemukan
    if (temp == NULL)
    {
        return;
    }

    // Jika node yang dihapus adalah node pertama
    if (temp == *head_ref)
    {
        *head_ref = temp->next;

        if (*head_ref != NULL)
        {
            (*head_ref)->prev = NULL;
        }
    }
    else
    {
        temp->prev->next = temp->next;

        // Jika bukan node terakhir
        if (temp->next != NULL)
        {
            temp->next->prev = temp->prev;
        }
    }

    // Hapus node
    free(temp);
}

// DISPLAY FORWARD (Dari Awal ke Akhir)
void displayForward(struct Node *head)
{
    struct Node *temp = head;

    printf("Forward : ");

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n\n");
}

// DISPLAY BACKWARD (Dari Akhir ke Awal)
void displayBackward(struct Node *head)
{
    // Jika list kosong
    if (head == NULL)
    {
        printf("Backward : List kosong\n");
        return;
    }

    struct Node *temp = head;

    // Cari node terakhir
    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    printf("Backward : ");

    // Tampilkan dari belakang ke depan
    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->prev;
    }

    printf("\n\n");
}

int main()
{
    struct Node *head = NULL; // Inisialisasi list kosong
    int pilihan, value, key;

    // Loop ini akan terus berjalan sampai pengguna memilih opsi 9 (Keluar)
    while (1)
    {
        printf("\nPilih Operasi Doubly Linked List\n");
        printf("1. Insert First\n");
        printf("2. Insert Last\n");
        printf("3. Insert After\n");
        printf("4. Delete First\n");
        printf("5. Delete Last\n");
        printf("6. Delete by Key\n");
        printf("7. Display Forward\n");
        printf("8. Display Backward\n");
        printf("9. Keluar\n");
        printf("-------------------------------\n");
        printf("Masukkan pilihan Anda (1-9): ");
        scanf("%d", &pilihan);

        switch (pilihan)
        {
        case 1:
            printf("Masukkan nilai yang ingin ditambahkan: ");
            scanf("%d", &value);
            insertFirst(&head, value);
            printf("Berhasil menambahkan %d di awal!\n", value);
            break;
        case 2:
            printf("Masukkan nilai yang ingin ditambahkan: ");
            scanf("%d", &value);
            insertLast(&head, value);
            printf("Berhasil menambahkan %d di akhir!\n", value);
            break;
        case 3:
            printf("Masukkan nilai acuan (key) yang sudah ada di list: ");
            scanf("%d", &key);
            printf("Masukkan nilai baru yang ingin ditambahkan: ");
            scanf("%d", &value);
            insertAfter(&head, key, value);
            break;
        case 4:
            deleteFirst(&head);
            printf("Berhasil menghapus data pertama!\n");
            break;
        case 5:
            deleteLast(&head);
            printf("Berhasil menghapus data terakhir!\n");
            break;
        case 6:
            printf("Masukkan nilai (key) yang ingin dihapus: ");
            scanf("%d", &key);
            deleteByKey(&head, key);
            printf("Proses penghapusan selesai.\n");
            break;
        case 7:
            displayForward(head);
            break;
        case 8:
            displayBackward(head);
            break;
        case 9:
            printf("Terima kasih! Program selesai\n");
            exit(0); // Menghentikan program sepenuhnya
        default:
            printf("Pilihan tidak valid! Silakan masukkan angka 1-9\n");
        }
    }

    return 0;
}
