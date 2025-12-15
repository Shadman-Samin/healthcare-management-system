#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PATIENT_FILE "patients.dat"
#define STAFF_FILE   "staff.dat"
#define TREAT_FILE   "treatments.dat"

#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "admin123"
#define ADMIN_EMAIL    "admin@hospital.com"

typedef struct {
    int id;
    char name[100];
    int age;
    char gender[10];
    char history[512];
    char assigned_doctor[100];
} Patient;

typedef struct {
    char username[50];
    char password[50];
    char fullname[100];
    char email[100];
    char role[50];
} Staff;

typedef struct {
    int patient_id;
    char date[20];
    char notes[512];
    char treated_by[100];
} Treatment;

void ensure_staff_file_exists();
int patient_exists(int id);
void press_enter_to_continue();

void register_patient();
void display_all_patients();
void search_patient();
void update_patient();
void delete_patient();
void view_doctor_assignments();
void view_all_treatments();

void admin_menu();
void staff_menu(const Staff *logged_staff);

Staff staff_login();
int staff_exists_username(const char *username);
void seed_sample_staff();

void add_treatment_interactive(const char *staff_user);
void view_patient_history_by_id(int pid);
void view_assigned_patients_for_staff(const char *staff_user);

void forget_password();

void write_to_file(const void *data, const char *filename, size_t size);
void* load_from_file(const char *filename, int *count, size_t size);

int main() {
    int choice;
    ensure_staff_file_exists();
    printf("---------------------------------------------------------\n");
    printf("Healthcare Management System - Main Menu\n");
    printf("1. Register Patient\n2. Login\n3. Forget Password\n4. Exit\nEnter your choice: ");
    while (scanf("%d", &choice) == 1) {
        switch (choice) {
            case 1: register_patient(); break;
            case 2: {
                int mchoice;
                printf("\nLogin Menu:\n1. Admin\n2. Staff\nEnter choice: ");
                scanf("%d", &mchoice);
                getchar();
                if (mchoice == 1) {
                    char uname[50], pass[50];
                    printf("Username: ");
                    fgets(uname, sizeof(uname), stdin);
                    uname[strcspn(uname, "\n")] = 0;
                    printf("Password: ");
                    fgets(pass, sizeof(pass), stdin);
                    pass[strcspn(pass, "\n")] = 0;
                    if (strcmp(uname, ADMIN_USERNAME) == 0 && strcmp(pass, ADMIN_PASSWORD) == 0) {
                        printf("Login Successful!\n");
                        admin_menu();
                    } else {
                        printf("Invalid credentials.\n");
                    }
                } else if (mchoice == 2) {
                    Staff logged = staff_login();
                    if (strlen(logged.username) > 0) {
                        printf("Login Successful! Welcome, %s.\n", logged.fullname);
                        staff_menu(&logged);
                    } else {
                        printf("Login failed.\n");
                    }
                } else {
                    printf("Invalid choice.\n");
                }
            } break;
            case 3: forget_password(); break;
            case 4:
                printf("Thank you for using the system!\nGoodbye.\n");
                exit(0);
            default: printf("Invalid choice.\n");
        }
        printf("\n---------------------------------------------------------\n");
        printf("Main Menu\n1. Register Patient\n2. Login\n3. Forget Password\n4. Exit\nEnter choice: ");
    }
    return 0;
}

void press_enter_to_continue() {
    printf("\nPress Enter to continue...");
    while (getchar() != '\n');
    getchar();
}

void ensure_staff_file_exists() {
    FILE *f = fopen(STAFF_FILE, "rb");
    if (!f) seed_sample_staff();
    else fclose(f);
}

void register_patient() {
    Patient p;
    printf("\nEnter ID: ");
    scanf("%d", &p.id);
    getchar();
    if (patient_exists(p.id)) {
        printf("ID exists.\n");
        return;
    }
    printf("Name: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = 0;
    printf("Age: ");
    scanf("%d", &p.age);
    getchar();
    printf("Gender: ");
    fgets(p.gender, sizeof(p.gender), stdin);
    p.gender[strcspn(p.gender, "\n")] = 0;
    printf("Medical History: ");
    fgets(p.history, sizeof(p.history), stdin);
    p.history[strcspn(p.history, "\n")] = 0;
    printf("Assign Doctor: ");
    fgets(p.assigned_doctor, sizeof(p.assigned_doctor), stdin);
    p.assigned_doctor[strcspn(p.assigned_doctor, "\n")] = 0;
    write_to_file(&p, PATIENT_FILE, sizeof(Patient));
    printf("Registration successful!\n");
}

int patient_exists(int id) {
    FILE *fp = fopen(PATIENT_FILE, "rb");
    if (!fp) return 0;
    Patient tmp;
    while (fread(&tmp, sizeof(Patient), 1, fp) == 1) {
        if (tmp.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void write_to_file(const void *data, const char *filename, size_t size) {
    FILE *fp = fopen(filename, "ab");
    if (!fp) {
        printf("Failed to open file.\n");
        return;
    }
    fwrite(data, size, 1, fp);
    fclose(fp);
}

void* load_from_file(const char *filename, int *count, size_t size) {
    *count = 0;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return NULL;
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    if (file_size == 0) {
        fclose(fp);
        return NULL;
    }
    rewind(fp);
    int n = file_size / size;
    void *arr = malloc(n * size);
    fread(arr, size, n, fp);
    fclose(fp);
    *count = n;
    return arr;
}

void display_all_patients() {
    int n;
    Patient *arr = load_from_file(PATIENT_FILE, &n, sizeof(Patient));
    if (!arr || n == 0) {
        printf("No patients found.\n");
        free(arr);
        return;
    }
printf("\n%-5s %-16s %-5s %-8s %-16s\n",
       "ID", "Name", "Age", "Gender", "Doctor");

for (int i = 0; i < n; ++i) {
    printf("%-5d %-16s %-5d %-8s %-16s\n",
           arr[i].id,
           arr[i].name,
           arr[i].age,
           arr[i].gender,
           strlen(arr[i].assigned_doctor) ? arr[i].assigned_doctor : "None");
    }
    free(arr);
}

void search_patient() {
    int choice;
    printf("\nSearch by:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);
    getchar();
    if (choice == 1) {
        int id;
        printf("ID: ");
        scanf("%d", &id);
        getchar();
        int n;
        Patient *arr = load_from_file(PATIENT_FILE, &n, sizeof(Patient));
        if (!arr) {
            printf("No patients found.\n");
            return;
        }
        int found = 0;
        for (int i = 0; i < n; ++i) {
            if (arr[i].id == id) {
                printf("Found:\nID: %d\nName: %s\nAge: %d\nGender: %s\nHistory: %s\nDoctor: %s\n",
                       arr[i].id, arr[i].name, arr[i].age, arr[i].gender, arr[i].history,
                       strlen(arr[i].assigned_doctor) ? arr[i].assigned_doctor : "None");
                found = 1;
                view_patient_history_by_id(arr[i].id);
                break;
            }
        }
        free(arr);
        if (!found) printf("ID %d not found.\n", id);
    } else if (choice == 2) {
        char nm[100];
        printf("Name: ");
        fgets(nm, sizeof(nm), stdin);
        nm[strcspn(nm, "\n")] = 0;
        int n;
        Patient *arr = load_from_file(PATIENT_FILE, &n, sizeof(Patient));
        if (!arr) {
            printf("No patients found.\n");
            return;
        }
        int found = 0;
        for (int i = 0; i < n; ++i) {
            if (strcasecmp(arr[i].name, nm) == 0) {
                printf("Found:\nID: %d\nName: %s\nAge: %d\nGender: %s\nHistory: %s\nDoctor: %s\n",
                       arr[i].id, arr[i].name, arr[i].age, arr[i].gender, arr[i].history,
                       strlen(arr[i].assigned_doctor) ? arr[i].assigned_doctor : "None");
                found = 1;
                view_patient_history_by_id(arr[i].id);
                break;
            }
        }
        free(arr);
        if (!found) printf("Name '%s' not found.\n", nm);
    } else {
        printf("Invalid choice.\n");
    }
}

void update_patient() {
    int id;
    printf("ID to update: ");
    scanf("%d", &id);
    getchar();
    int n;
    Patient *arr = load_from_file(PATIENT_FILE, &n, sizeof(Patient));
    if (!arr) {
        printf("No patients found.\n");
        return;
    }
    int idx = -1;
    for (int i = 0; i < n; ++i) if (arr[i].id == id) idx = i;
    if (idx == -1) {
        printf("ID %d not found.\n", id);
        free(arr);
        return;
    }
    Patient p = arr[idx];
    free(arr);
    printf("Field to update (Name/Age/Gender/History/Doctor): ");
    char field[50];
    fgets(field, sizeof(field), stdin);
    field[strcspn(field, "\n")] = 0;
    if (strcasecmp(field, "Name") == 0) {
        printf("New Name: ");
        fgets(p.name, sizeof(p.name), stdin);
        p.name[strcspn(p.name, "\n")] = 0;
    } else if (strcasecmp(field, "Age") == 0) {
        printf("New Age: ");
        scanf("%d", &p.age);
        getchar();
    } else if (strcasecmp(field, "Gender") == 0) {
        printf("New Gender: ");
        fgets(p.gender, sizeof(p.gender), stdin);
        p.gender[strcspn(p.gender, "\n")] = 0;
    } else if (strcasecmp(field, "History") == 0) {
        printf("New History: ");
        fgets(p.history, sizeof(p.history), stdin);
        p.history[strcspn(p.history, "\n")] = 0;
    } else if (strcasecmp(field, "Doctor") == 0) {
        printf("New Doctor: ");
        fgets(p.assigned_doctor, sizeof(p.assigned_doctor), stdin);
        p.assigned_doctor[strcspn(p.assigned_doctor, "\n")] = 0;
    } else {
        printf("Unknown field.\n");
        return;
    }
    FILE *fp = fopen(PATIENT_FILE, "rb+");
    if (!fp) {
        printf("Failed to open file.\n");
        return;
    }
    Patient tmp;
    while (fread(&tmp, sizeof(Patient), 1, fp) == 1) {
        if (tmp.id == p.id) {
            fseek(fp, -sizeof(Patient), SEEK_CUR);
            fwrite(&p, sizeof(Patient), 1, fp);
            fclose(fp);
            printf("Updated successfully!\n");
            return;
        }
    }
    fclose(fp);
}

void delete_patient() {
    int id;
    printf("ID to delete: ");
    scanf("%d", &id);
    getchar();
    printf("Confirm delete? (Y/N): ");
    char c;
    scanf("%c", &c);
    getchar();
    if (c == 'Y' || c == 'y') {
        FILE *fp = fopen(PATIENT_FILE, "rb");
        if (!fp) {
            printf("Failed to open file.\n");
            return;
        }
        FILE *tf = fopen("tmp.dat", "wb");
        if (!tf) {
            fclose(fp);
            return;
        }
        Patient p;
        int removed = 0;
        while (fread(&p, sizeof(Patient), 1, fp) == 1) {
            if (p.id == id) {
                removed = 1;
                continue;
            }
            fwrite(&p, sizeof(Patient), 1, tf);
        }
        fclose(fp);
        fclose(tf);
        remove(PATIENT_FILE);
        rename("tmp.dat", PATIENT_FILE);
        if (removed) printf("Deleted successfully!\n");
        else printf("ID %d not found.\n", id);
    } else {
        printf("Delete cancelled.\n");
    }
}

void add_treatment_interactive(const char *staff_user) {
    Treatment t;
    printf("Patient ID: ");
    scanf("%d", &t.patient_id);
    getchar();
    if (!patient_exists(t.patient_id)) {
        printf("ID %d not found.\n", t.patient_id);
        return;
    }
    printf("Date (YYYY-MM-DD): ");
    fgets(t.date, sizeof(t.date), stdin);
    t.date[strcspn(t.date, "\n")] = 0;
    printf("Notes: ");
    fgets(t.notes, sizeof(t.notes), stdin);
    t.notes[strcspn(t.notes, "\n")] = 0;
    strncpy(t.treated_by, staff_user, sizeof(t.treated_by)-1);
    t.treated_by[sizeof(t.treated_by)-1] = '\0';
    write_to_file(&t, TREAT_FILE, sizeof(Treatment));
    printf("Treatment added successfully!\n");
}

void view_patient_history_by_id(int pid) {
    int cnt = 0;
    Treatment *arr = load_from_file(TREAT_FILE, &cnt, sizeof(Treatment));
    if (!arr || cnt == 0) {
        printf("No treatments for ID %d.\n", pid);
        free(arr);
        return;
    }
    printf("Treatments for ID %d:\n", pid);
    for (int i = 0; i < cnt; ++i) {
        if (arr[i].patient_id == pid) {
            printf(" - [%s] By: %s\n   Notes: %s\n", arr[i].date, arr[i].treated_by, arr[i].notes);
        }
    }
    free(arr);
}

void view_doctor_assignments() {
    int n;
    Patient *arr = load_from_file(PATIENT_FILE, &n, sizeof(Patient));
    if (!arr || n == 0) {
        printf("No patients found.\n");
        free(arr);
        return;
    }
    printf("\nDoctor Assignments:\n");
    for (int i = 0; i < n; ++i) {
        if (strlen(arr[i].assigned_doctor) > 0) {
            printf("%-15s -> ID: %d, Name: %s\n", arr[i].assigned_doctor, arr[i].id, arr[i].name);
        }
    }
    free(arr);
}

void view_all_treatments() {
    int n;
    Treatment *arr = load_from_file(TREAT_FILE, &n, sizeof(Treatment));
    if (!arr || n == 0) {
        printf("No treatments found.\n");
        free(arr);
        return;
    }
    printf("\nAll Treatments:\n");
    for (int i = 0; i < n; ++i) {
        printf("ID: %d | Date: %s | By: %s\nNotes: %s\n-----------------------------------\n",
               arr[i].patient_id, arr[i].date, arr[i].treated_by, arr[i].notes);
    }
    free(arr);
}

void admin_menu() {
    int choice;
    do {
        printf("\nAdmin Menu\n1. View Patients\n2. Search Patient\n3. Add Patient\n4. Update Patient\n5. Delete Patient\n6. View Doctors\n7. View Treatments\n8. Logout\nEnter choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1: display_all_patients(); break;
            case 2: search_patient(); break;
            case 3: register_patient(); break;
            case 4: update_patient(); break;
            case 5: delete_patient(); break;
            case 6: view_doctor_assignments(); break;
            case 7: view_all_treatments(); break;
            case 8: printf("Logged out.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 8);
}

void staff_menu(const Staff *logged_staff) {
    int choice;
    do {
        printf("\nStaff Menu\n1. View Assigned Patients\n2. Add Treatment\n3. Search Patient\n4. View History\n5. Logout\nEnter choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1: view_assigned_patients_for_staff(logged_staff->username); break;
            case 2: add_treatment_interactive(logged_staff->username); break;
            case 3: search_patient(); break;
            case 4: {
                int pid;
                printf("Patient ID: ");
                scanf("%d", &pid);
                getchar();
                view_patient_history_by_id(pid);
            } break;
            case 5: printf("Logged out.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
}

void seed_sample_staff() {
    Staff s1 = {"dr_rahman", "docpass1", "Dr. Rahman", "rahman@hospital.com", "Doctor"};
    Staff s2 = {"nurse_alia", "nursepwd", "Alia Khan", "alia@hospital.com", "Nurse"};
    write_to_file(&s1, STAFF_FILE, sizeof(Staff));
    write_to_file(&s2, STAFF_FILE, sizeof(Staff));
}

Staff staff_login() {
    Staff empty = {"", "", "", "", ""};
    char uname[50], pwd[50];
    printf("Username: ");
    fgets(uname, sizeof(uname), stdin);
    uname[strcspn(uname, "\n")] = 0;
    printf("Password: ");
    fgets(pwd, sizeof(pwd), stdin);
    pwd[strcspn(pwd, "\n")] = 0;
    int n;
    Staff *arr = load_from_file(STAFF_FILE, &n, sizeof(Staff));
    if (!arr) return empty;
    for (int i = 0; i < n; ++i) {
        if (strcmp(arr[i].username, uname) == 0 && strcmp(arr[i].password, pwd) == 0) {
            Staff found = arr[i];
            free(arr);
            return found;
        }
    }
    free(arr);
    return empty;
}

void view_assigned_patients_for_staff(const char *staff_user) {
    int n;
    Patient *arr = load_from_file(PATIENT_FILE, &n, sizeof(Patient));
    if (!arr || n == 0) {
        printf("No patients found.\n");
        free(arr);
        return;
    }
    printf("\nAssigned Patients:\nID\tName\tAge\n");
    int any = 0;
    for (int i = 0; i < n; ++i) {
        if (strcasecmp(arr[i].assigned_doctor, staff_user) == 0) {
            printf("%d\t%-15s\t%d\n", arr[i].id, arr[i].name, arr[i].age);
            any = 1;
        }
    }
    if (!any) printf("No patients assigned.\n");
    free(arr);
}

void forget_password() {
    printf("\nForget Password\n1. Admin\n2. Staff\nEnter choice: ");
    int c;
    scanf("%d", &c);
    getchar();
    if (c == 1) {
        char uname[50], email[100];
        printf("Username: ");
        fgets(uname, sizeof(uname), stdin);
        uname[strcspn(uname, "\n")] = 0;
        printf("Email: ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = 0;
        if (strcmp(uname, ADMIN_USERNAME) == 0 && strcmp(email, ADMIN_EMAIL) == 0) {
            printf("Password: %s\n", ADMIN_PASSWORD);
        } else {
            printf("Invalid credentials.\n");
        }
    } else if (c == 2) {
        char uname[50], email[100];
        printf("Username: ");
        fgets(uname, sizeof(uname), stdin);
        uname[strcspn(uname, "\n")] = 0;
        printf("Email: ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = 0;
        int n;
        Staff *arr = load_from_file(STAFF_FILE, &n, sizeof(Staff));
        if (!arr) {
            printf("No staff found.\n");
            return;
        }
        int found = 0;
        for (int i = 0; i < n; ++i) {
            if (strcmp(arr[i].username, uname) == 0 && strcmp(arr[i].email, email) == 0) {
                printf("Password: %s\n", arr[i].password);
                found = 1;
                break;
            }
        }
        if (!found) printf("Invalid credentials.\n");
        free(arr);
    } else {
        printf("Invalid choice.\n");
    }
}