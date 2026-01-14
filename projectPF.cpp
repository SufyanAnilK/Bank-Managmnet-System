#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define FILE_NAME "bank_data.csv"

// Structure to store customer information
typedef struct {
    int account_number;
    char name[100];
    char password[50];
    char cell_number[20];
    char email[100];
    char cnic[20];
    float balance;
    int is_active;
} Customer;

// Global variables
Customer customers[MAX_CUSTOMERS];
int customer_count = 0;
int next_account_number = 1001;

// Function prototypes
void load_data_from_file();
void save_data_to_file();
void add_customer();
void delete_customer();
void view_all_customers();
void update_customer();
void search_customer();
void sort_customers_by_name();
void sort_customers_by_account();
void customer_signup();
int customer_login();
void customer_menu(int customer_index);
void deposit(int customer_index);
void withdraw(int customer_index);
void check_balance(int customer_index);
void transfer_money(int customer_index);
void view_profile(int customer_index);
void clear_input_buffer();
int find_customer_by_account(int account_number);
int find_customer_by_name(char *name);
void display_customer(Customer *c);
void swap_customers(Customer *a, Customer *b);
int validate_email(char *email);
int validate_cnic(char *cnic);
int validate_cell(char *cell);

// Main function
int main() {
    int choice;
    int banker_choice;
    int customer_choice;
    int logged_in_index;
    
    // Load existing data from file
    load_data_from_file();
    
    printf("\n");
    printf("+--------------------------------------------------+\n");
    printf("¦         BANK MANAGEMENT SYSTEM                   ¦\n");
    printf("¦              Welcome!                            ¦\n");
    printf("+--------------------------------------------------+\n");
    
    do {
        printf("\n");
        printf("+--------------------------------------+\n");
        printf("¦           MAIN MENU                  ¦\n");
        printf("+--------------------------------------¦\n");
        printf("¦  1. Banker                           ¦\n");
        printf("¦  2. Customer                         ¦\n");
        printf("¦  3. Exit                             ¦\n");
        printf("+--------------------------------------+\n");
        
        printf("\nPlease Select a number: ");
        scanf("%d", &choice);
        clear_input_buffer();
        
        switch(choice) {
            case 1:
                // Banker Authentication
                {
                    char banker_pass[50];
                    printf("\n===== Banker Login =====\n");
                    printf("Enter Banker Password: ");
                    scanf("%s", banker_pass);
                    clear_input_buffer();
                    
                    if(strcmp(banker_pass, "admin123") != 0) {
                        printf("\n? Invalid Password! Access Denied.\n");
                        break;
                    }
                    printf("\n? Access Granted!\n");
                }
                
                printf("\n");
                printf("+--------------------------------------+\n");
                printf("¦         BANKER PORTAL                ¦\n");
                printf("+--------------------------------------+\n");
                
                do {
                    printf("\n");
                    printf("+--------------------------------------+\n");
                    printf("¦         BANKER MENU                  ¦\n");
                    printf("+--------------------------------------¦\n");
                    printf("¦  1. Add Customer                     ¦\n");
                    printf("¦  2. Delete Customer                  ¦\n");
                    printf("¦  3. View All Customers               ¦\n");
                    printf("¦  4. Update Customer Information      ¦\n");
                    printf("¦  5. Search Customer                  ¦\n");
                    printf("¦  6. Sort Customers by Name           ¦\n");
                    printf("¦  7. Sort Customers by Account No.    ¦\n");
                    printf("¦  8. Back to Main Menu                ¦\n");
                    printf("¦  9. Exit Program                     ¦\n");
                    printf("+--------------------------------------+\n");
                    
                    printf("\nPlease Select a number: ");
                    scanf("%d", &banker_choice);
                    clear_input_buffer();
                    printf("\n");
                    
                    switch(banker_choice) {
                        case 1:
                            add_customer();
                            break;
                            
                        case 2:
                            delete_customer();
                            break;
                            
                        case 3:
                            view_all_customers();
                            break;
                        
                        case 4:
                            update_customer();
                            break;
                            
                        case 5:
                            search_customer();
                            break;
                            
                        case 6:
                            sort_customers_by_name();
                            printf("? Customers sorted by name successfully!\n");
                            view_all_customers();
                            break;
                            
                        case 7:
                            sort_customers_by_account();
                            printf("? Customers sorted by account number successfully!\n");
                            view_all_customers();
                            break;
                            
                        case 8:
                            printf("Returning to Main Menu...\n");
                            break;
                            
                        case 9:
                            save_data_to_file();
                            printf("\n? Data saved successfully!\n");
                            printf("\nExiting... Please come again!!!\n");
                            return 0;
                            
                        default:
                            printf("? Please enter a correct number (1-9)\n");
                    }
                } while(banker_choice != 8);
                break;
                
            case 2:
                printf("\n");
                printf("+--------------------------------------+\n");
                printf("¦        CUSTOMER PORTAL               ¦\n");
                printf("+--------------------------------------+\n");
                
                do {
                    printf("\n");
                    printf("+--------------------------------------+\n");
                    printf("¦        CUSTOMER MENU                 ¦\n");
                    printf("+--------------------------------------¦\n");
                    printf("¦  1. Sign Up                          ¦\n");
                    printf("¦  2. Login                            ¦\n");
                    printf("¦  3. Back to Main Menu                ¦\n");
                    printf("¦  4. Exit Program                     ¦\n");
                    printf("+--------------------------------------+\n");
                    
                    printf("\nPlease Select a number: ");
                    scanf("%d", &customer_choice);
                    clear_input_buffer();
                    printf("\n");
                    
                    switch(customer_choice) {
                        case 1:
                            customer_signup();
                            break;
                            
                        case 2:
                            logged_in_index = customer_login();
                            if(logged_in_index >= 0) {
                                customer_menu(logged_in_index);
                            }
                            break;
                            
                        case 3:
                            printf("Returning to Main Menu...\n");
                            break;
                            
                        case 4:
                            save_data_to_file();
                            printf("\n? Data saved successfully!\n");
                            printf("\nExiting... Please come again!!!\n");
                            return 0;
                            
                        default:
                            printf("? Please enter a correct number (1-4)\n");
                    }
                } while(customer_choice != 3);
                break;
                
            case 3:
                save_data_to_file();
                printf("\n? Data saved successfully!\n");
                printf("\nExiting... Please come again!!!\n");
                return 0;
            
            default:
                printf("\n? Please enter a correct number (1-3)\n");
        }
    } while(1);
    
    return 0;
}

// Function to clear input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Function to load data from CSV file
void load_data_from_file() {
    FILE *file = fopen(FILE_NAME, "r");
    
    if(file == NULL) {
        printf("Note: No existing data file found. Starting fresh.\n");
        return;
    }
    
    char line[500];
    // Skip header line
    fgets(line, sizeof(line), file);
    
    while(fgets(line, sizeof(line), file) != NULL && customer_count < MAX_CUSTOMERS) {
        Customer *c = &customers[customer_count];
        
        char *token = strtok(line, ",");
        if(token) c->account_number = atoi(token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(c->name, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(c->password, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(c->cell_number, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(c->email, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(c->cnic, token);
        
        token = strtok(NULL, ",");
        if(token) c->balance = atof(token);
        
        token = strtok(NULL, ",\n");
        if(token) c->is_active = atoi(token);
        
        if(c->account_number >= next_account_number) {
            next_account_number = c->account_number + 1;
        }
        
        customer_count++;
    }
    
    fclose(file);
    printf("? Loaded %d customers from database.\n", customer_count);
}

// Function to save data to CSV file
void save_data_to_file() {
    FILE *file = fopen(FILE_NAME, "w");
    
    if(file == NULL) {
        printf("? Error: Could not open file for writing!\n");
        return;
    }
    
    // Write header
    fprintf(file, "Account_Number,Name,Password,Cell_Number,Email,CNIC,Balance,Is_Active\n");
    
    // Write customer data
    for(int i = 0; i < customer_count; i++) {
        Customer *c = &customers[i];
        fprintf(file, "%d,%s,%s,%s,%s,%s,%.2f,%d\n",
                c->account_number,
                c->name,
                c->password,
                c->cell_number,
                c->email,
                c->cnic,
                c->balance,
                c->is_active);
    }
    
    fclose(file);
}

// Function to validate email
int validate_email(char *email) {
    char *at = strchr(email, '@');
    char *dot = strrchr(email, '.');
    
    if(at == NULL || dot == NULL) return 0;
    if(at > dot) return 0;
    if(strlen(email) < 5) return 0;
    
    return 1;
}

// Function to validate CNIC (13 digits)
int validate_cnic(char *cnic) {
    int len = strlen(cnic);
    if(len != 13) return 0;
    
    for(int i = 0; i < len; i++) {
        if(cnic[i] < '0' || cnic[i] > '9') return 0;
    }
    return 1;
}

// Function to validate cell number (11 digits)
int validate_cell(char *cell) {
    int len = strlen(cell);
    if(len != 11) return 0;
    
    for(int i = 0; i < len; i++) {
        if(cell[i] < '0' || cell[i] > '9') return 0;
    }
    return 1;
}

// Function to add a new customer (Banker)
void add_customer() {
    if(customer_count >= MAX_CUSTOMERS) {
        printf("? Error: Maximum customer limit reached!\n");
        return;
    }
    
    printf("===== Add New Customer =====\n\n");
    
    Customer *c = &customers[customer_count];
    c->account_number = next_account_number++;
    c->is_active = 1;
    c->balance = 0.0;
    
    printf("Enter Customer Name: ");
    fgets(c->name, sizeof(c->name), stdin);
    c->name[strcspn(c->name, "\n")] = 0; // Remove newline
    
    // Validate name
    if(strlen(c->name) < 2) {
        printf("? Error: Name too short!\n");
        return;
    }
    
    do {
        printf("Enter Cell Number (11 digits): ");
        scanf("%s", c->cell_number);
        clear_input_buffer();
        
        if(!validate_cell(c->cell_number)) {
            printf("? Invalid cell number! Must be 11 digits.\n");
        }
    } while(!validate_cell(c->cell_number));
    
    do {
        printf("Enter Email: ");
        scanf("%s", c->email);
        clear_input_buffer();
        
        if(!validate_email(c->email)) {
            printf("? Invalid email format!\n");
        }
    } while(!validate_email(c->email));
    
    do {
        printf("Enter CNIC (13 digits without dashes): ");
        scanf("%s", c->cnic);
        clear_input_buffer();
        
        if(!validate_cnic(c->cnic)) {
            printf("? Invalid CNIC! Must be 13 digits.\n");
        }
    } while(!validate_cnic(c->cnic));
    
    printf("Enter Password: ");
    scanf("%s", c->password);
    clear_input_buffer();
    
    printf("Enter Initial Deposit Amount: ");
    scanf("%f", &c->balance);
    clear_input_buffer();
    
    if(c->balance < 0) {
        c->balance = 0;
    }
    
    customer_count++;
    save_data_to_file();
    
    printf("\n");
    printf("+--------------------------------------------------+\n");
    printf("¦     ? Customer Added Successfully!              ¦\n");
    printf("+--------------------------------------------------+\n");
    printf("\n");
    printf("Account Details:\n");
    printf("------------------------------------\n");
    printf("Account Number: %d\n", c->account_number);
    printf("Name: %s\n", c->name);
    printf("Cell: %s\n", c->cell_number);
    printf("Email: %s\n", c->email);
    printf("CNIC: %s\n", c->cnic);
    printf("Balance: Rs. %.2f\n", c->balance);
    printf("------------------------------------\n");
}

// Function to delete a customer
void delete_customer() {
    if(customer_count == 0) {
        printf("? No customers to delete!\n");
        return;
    }
    
    int account_no;
    printf("===== Delete Customer =====\n\n");
    printf("Enter Account Number to delete: ");
    scanf("%d", &account_no);
    clear_input_buffer();
    
    int index = find_customer_by_account(account_no);
    
    if(index == -1) {
        printf("? Customer with account number %d not found!\n", account_no);
        return;
    }
    
    Customer *c = &customers[index];
    
    printf("\nCustomer Found:\n");
    display_customer(c);
    
    char confirm;
    printf("\nAre you sure you want to delete this customer? (y/n): ");
    scanf("%c", &confirm);
    clear_input_buffer();
    
    if(confirm == 'y' || confirm == 'Y') {
        // Shift all customers after this index
        for(int i = index; i < customer_count - 1; i++) {
            customers[i] = customers[i + 1];
        }
        customer_count--;
        save_data_to_file();
        printf("\n? Customer deleted successfully!\n");
    } else {
        printf("\n? Deletion cancelled.\n");
    }
}

// Function to view all customers
void view_all_customers() {
    if(customer_count == 0) {
        printf("? No customers in the system!\n");
        return;
    }
    
    printf("===== All Customers (%d) =====\n\n", customer_count);
    printf("------------------------------------------------------------------------------------------------------\n");
    printf("%-8s | %-20s | %-15s | %-25s | %-15s | %-12s | %-10s\n",
           "Acc No.", "Name", "Cell", "Email", "CNIC", "Balance", "Status");
    printf("------------------------------------------------------------------------------------------------------\n");
    
    for(int i = 0; i < customer_count; i++) {
        Customer *c = &customers[i];
        printf("%-8d | %-20s | %-15s | %-25s | %-15s | Rs.%-9.2f | %-10s\n",
               c->account_number,
               c->name,
               c->cell_number,
               c->email,
               c->cnic,
               c->balance,
               c->is_active ? "Active" : "Inactive");
    }
    printf("------------------------------------------------------------------------------------------------------\n");
}

// Function to update customer information
void update_customer() {
    if(customer_count == 0) {
        printf("? No customers to update!\n");
        return;
    }
    
    int account_no;
    printf("===== Update Customer Information =====\n\n");
    printf("Enter Account Number to update: ");
    scanf("%d", &account_no);
    clear_input_buffer();
    
    int index = find_customer_by_account(account_no);
    
    if(index == -1) {
        printf("? Customer with account number %d not found!\n", account_no);
        return;
    }
    
    Customer *c = &customers[index];
    
    printf("\nCurrent Customer Information:\n");
    display_customer(c);
    
    int update_choice;
    do {
        printf("\n");
        printf("+--------------------------------------+\n");
        printf("¦      What do you want to update?     ¦\n");
        printf("+--------------------------------------¦\n");
        printf("¦  1. Name                             ¦\n");
        printf("¦  2. Cell Number                      ¦\n");
        printf("¦  3. Email                            ¦\n");
        printf("¦  4. CNIC                             ¦\n");
        printf("¦  5. Password                         ¦\n");
        printf("¦  6. Balance                          ¦\n");
        printf("¦  7. Toggle Active/Inactive Status    ¦\n");
        printf("¦  8. Done - Go Back                   ¦\n");
        printf("+--------------------------------------+\n");
        
        printf("\nSelect option: ");
        scanf("%d", &update_choice);
        clear_input_buffer();
        
        switch(update_choice) {
            case 1:
                printf("Enter new Name: ");
                fgets(c->name, sizeof(c->name), stdin);
                c->name[strcspn(c->name, "\n")] = 0;
                printf("? Name updated!\n");
                break;
                
            case 2:
                do {
                    printf("Enter new Cell Number (11 digits): ");
                    scanf("%s", c->cell_number);
                    clear_input_buffer();
                    
                    if(!validate_cell(c->cell_number)) {
                        printf("? Invalid cell number!\n");
                    }
                } while(!validate_cell(c->cell_number));
                printf("? Cell number updated!\n");
                break;
                
            case 3:
                do {
                    printf("Enter new Email: ");
                    scanf("%s", c->email);
                    clear_input_buffer();
                    
                    if(!validate_email(c->email)) {
                        printf("? Invalid email!\n");
                    }
                } while(!validate_email(c->email));
                printf("? Email updated!\n");
                break;
                
            case 4:
                do {
                    printf("Enter new CNIC (13 digits): ");
                    scanf("%s", c->cnic);
                    clear_input_buffer();
                    
                    if(!validate_cnic(c->cnic)) {
                        printf("? Invalid CNIC!\n");
                    }
                } while(!validate_cnic(c->cnic));
                printf("? CNIC updated!\n");
                break;
                
            case 5:
                printf("Enter new Password: ");
                scanf("%s", c->password);
                clear_input_buffer();
                printf("? Password updated!\n");
                break;
                
            case 6:
                printf("Enter new Balance: ");
                scanf("%f", &c->balance);
                clear_input_buffer();
                printf("? Balance updated!\n");
                break;
                
            case 7:
                c->is_active = !c->is_active;
                printf("? Status changed to: %s\n", c->is_active ? "Active" : "Inactive");
                break;
                
            case 8:
                printf("Saving changes...\n");
                break;
                
            default:
                printf("? Invalid option!\n");
        }
    } while(update_choice != 8);
    
    save_data_to_file();
    printf("? All changes saved successfully!\n");
}

// Function to search customer
void search_customer() {
    if(customer_count == 0) {
        printf("? No customers in the system!\n");
        return;
    }
    
    int search_choice;
    printf("===== Search Customer =====\n\n");
    printf("Search by:\n");
    printf("1. Account Number\n");
    printf("2. Name\n");
    printf("3. CNIC\n");
    printf("4. Cell Number\n");
    printf("\nSelect option: ");
    scanf("%d", &search_choice);
    clear_input_buffer();
    
    int found = 0;
    
    switch(search_choice) {
        case 1: {
            int acc_no;
            printf("Enter Account Number: ");
            scanf("%d", &acc_no);
            clear_input_buffer();
            
            int index = find_customer_by_account(acc_no);
            if(index != -1) {
                printf("\n? Customer Found!\n\n");
                display_customer(&customers[index]);
                found = 1;
            }
            break;
        }
        
        case 2: {
            char search_name[100];
            printf("Enter Name to search: ");
            fgets(search_name, sizeof(search_name), stdin);
            search_name[strcspn(search_name, "\n")] = 0;
            
            printf("\nSearch Results:\n");
            printf("------------------------------------\n");
            
            for(int i = 0; i < customer_count; i++) {
                // Case-insensitive partial match
                char *pos = strstr(customers[i].name, search_name);
                if(pos != NULL) {
                    display_customer(&customers[i]);
                    printf("\n");
                    found = 1;
                }
            }
            break;
        }
        
        case 3: {
            char search_cnic[20];
            printf("Enter CNIC: ");
            scanf("%s", search_cnic);
            clear_input_buffer();
            
            for(int i = 0; i < customer_count; i++) {
                if(strcmp(customers[i].cnic, search_cnic) == 0) {
                    printf("\n? Customer Found!\n\n");
                    display_customer(&customers[i]);
                    found = 1;
                    break;
                }
            }
            break;
        }
        
        case 4: {
            char search_cell[20];
            printf("Enter Cell Number: ");
            scanf("%s", search_cell);
            clear_input_buffer();
            
            for(int i = 0; i < customer_count; i++) {
                if(strcmp(customers[i].cell_number, search_cell) == 0) {
                    printf("\n? Customer Found!\n\n");
                    display_customer(&customers[i]);
                    found = 1;
                    break;
                }
            }
            break;
        }
        
        default:
            printf("? Invalid option!\n");
            return;
    }
    
    if(!found) {
        printf("\n? No customer found with the given criteria.\n");
    }
}

// Function to swap two customers (for sorting)
void swap_customers(Customer *a, Customer *b) {
    Customer temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort customers by name (Bubble Sort)
void sort_customers_by_name() {
    if(customer_count < 2) return;
    
    for(int i = 0; i < customer_count - 1; i++) {
        for(int j = 0; j < customer_count - i - 1; j++) {
            if(strcmp(customers[j].name, customers[j + 1].name) > 0) {
                swap_customers(&customers[j], &customers[j + 1]);
            }
        }
    }
    save_data_to_file();
}

// Function to sort customers by account number (Bubble Sort)
void sort_customers_by_account() {
    if(customer_count < 2) return;
    
    for(int i = 0; i < customer_count - 1; i++) {
        for(int j = 0; j < customer_count - i - 1; j++) {
            if(customers[j].account_number > customers[j + 1].account_number) {
                swap_customers(&customers[j], &customers[j + 1]);
            }
        }
    }
    save_data_to_file();
}

// Function to find customer by account number
int find_customer_by_account(int account_number) {
    for(int i = 0; i < customer_count; i++) {
        if(customers[i].account_number == account_number) {
            return i;
        }
    }
    return -1;
}

// Function to find customer by name
int find_customer_by_name(char *name) {
    for(int i = 0; i < customer_count; i++) {
        if(strcmp(customers[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display customer details
void display_customer(Customer *c) {
    printf("+--------------------------------------+\n");
    printf("¦  Account Number: %-20d¦\n", c->account_number);
    printf("¦  Name: %-29s¦\n", c->name);
    printf("¦  Cell: %-29s¦\n", c->cell_number);
    printf("¦  Email: %-28s¦\n", c->email);
    printf("¦  CNIC: %-29s¦\n", c->cnic);
    printf("¦  Balance: Rs. %-22.2f¦\n", c->balance);
    printf("¦  Status: %-27s¦\n", c->is_active ? "Active" : "Inactive");
    printf("+--------------------------------------+\n");
}

// Function for customer signup
void customer_signup() {
    if(customer_count >= MAX_CUSTOMERS) {
        printf("? Error: Maximum customer limit reached!\n");
        return;
    }
    
    printf("===== Customer Sign Up =====\n\n");
    
    Customer *c = &customers[customer_count];
    c->account_number = next_account_number++;
    c->is_active = 1;
    c->balance = 0.0;
    
    printf("Enter Your Full Name: ");
    fgets(c->name, sizeof(c->name), stdin);
    c->name[strcspn(c->name, "\n")] = 0;
    
    if(strlen(c->name) < 2) {
        printf("? Error: Name too short!\n");
        return;
    }
    
    do {
        printf("Enter Cell Number (11 digits): ");
        scanf("%s", c->cell_number);
        clear_input_buffer();
        
        if(!validate_cell(c->cell_number)) {
            printf("? Invalid cell number! Must be 11 digits.\n");
        }
    } while(!validate_cell(c->cell_number));
    
    do {
        printf("Enter Email: ");
        scanf("%s", c->email);
        clear_input_buffer();
        
        if(!validate_email(c->email)) {
            printf("? Invalid email format!\n");
        }
    } while(!validate_email(c->email));
    
    do {
        printf("Enter CNIC (13 digits without dashes): ");
        scanf("%s", c->cnic);
        clear_input_buffer();
        
        if(!validate_cnic(c->cnic)) {
            printf("? Invalid CNIC! Must be 13 digits.\n");
        }
    } while(!validate_cnic(c->cnic));
    
    char password1[50], password2[50];
    do {
        printf("Create Password: ");
        scanf("%s", password1);
        clear_input_buffer();
        
        printf("Confirm Password: ");
        scanf("%s", password2);
        clear_input_buffer();
        
        if(strcmp(password1, password2) != 0) {
            printf("? Passwords do not match! Try again.\n");
        }
    } while(strcmp(password1, password2) != 0);
    
    strcpy(c->password, password1);
    
    printf("Enter Initial Deposit Amount (minimum Rs. 100): ");
    scanf("%f", &c->balance);
    clear_input_buffer();
    
    if(c->balance < 100) {
        printf("? Minimum deposit is Rs. 100. Setting balance to Rs. 100\n");
        c->balance = 100;
    }
    
    customer_count++;
    save_data_to_file();
    
    printf("\n");
    printf("+--------------------------------------------------+\n");
    printf("¦  ? Account Created Successfully!                ¦\n");
    printf("+--------------------------------------------------+\n");
    printf("\n");
    printf("Your Account Number: %d\n", c->account_number);
    printf("Please remember your account number and password for login.\n");
}

// Function for customer login
int customer_login() {
    printf("===== Customer Login =====\n\n");
    
    int account_no;
    char password[50];
    
    printf("Enter Account Number: ");
    scanf("%d", &account_no);
    clear_input_buffer();
    
    printf("Enter Password: ");
    scanf("%s", password);
    clear_input_buffer();
    
    int index = find_customer_by_account(account_no);
    
    if(index == -1) {
        printf("\n? Account not found!\n");
        return -1;
    }
    
    if(strcmp(customers[index].password, password) != 0) {
        printf("\n? Incorrect password!\n");
        return -1;
    }
    
    if(!customers[index].is_active) {
        printf("\n? Account is inactive! Please contact banker.\n");
        return -1;
    }
    
    printf("\n? Login Successful!\n");
    printf("Welcome, %s!\n", customers[index].name);
    
    return index;
}

// Customer menu after login
void customer_menu(int customer_index) {
    int choice;
    Customer *c = &customers[customer_index];
    
    do {
        printf("\n");
        printf("+--------------------------------------+\n");
        printf("¦  Welcome, %-26s ¦\n", c->name);
        printf("+--------------------------------------+\n");
        printf("\n");
        printf("+--------------------------------------+\n");
        printf("¦         CUSTOMER DASHBOARD           ¦\n");
        printf("+--------------------------------------¦\n");
        printf("¦  1. Deposit Money                    ¦\n");
        printf("¦  2. Withdraw Money                   ¦\n");
        printf("¦  3. Check Balance                    ¦\n");
        printf("¦  4. Transfer Money                   ¦\n");
        printf("¦  5. View Profile                     ¦\n");
        printf("¦  6. Change Password                  ¦\n");
        printf("¦  7. Logout                           ¦\n");
        printf("+--------------------------------------+\n");
        
        printf("\nSelect option: ");
        scanf("%d", &choice);
        clear_input_buffer();
        
        switch(choice) {
            case 1:
                deposit(customer_index);
                break;
                
            case 2:
                withdraw(customer_index);
                break;
                
            case 3:
                check_balance(customer_index);
                break;
                
            case 4:
                transfer_money(customer_index);
                break;
                
            case 5:
                view_profile(customer_index);
                break;
                
            case 6: {
                char old_pass[50], new_pass[50], confirm_pass[50];
                printf("\n===== Change Password =====\n\n");
                
                printf("Enter Current Password: ");
                scanf("%s", old_pass);
                clear_input_buffer();
                
                if(strcmp(c->password, old_pass) != 0) {
                    printf("\n? Incorrect current password!\n");
                    break;
                }
                
                printf("Enter New Password: ");
                scanf("%s", new_pass);
                clear_input_buffer();
                
                printf("Confirm New Password: ");
                scanf("%s", confirm_pass);
                clear_input_buffer();
                
                if(strcmp(new_pass, confirm_pass) != 0) {
                    printf("\n? Passwords do not match!\n");
                    break;
                }
                
                strcpy(c->password, new_pass);
                save_data_to_file();
                printf("\n? Password changed successfully!\n");
                break;
            }
                
            case 7:
                printf("\nLogging out...\n");
                printf("Thank you for using our services!\n");
                break;
                
            default:
                printf("\n? Invalid option!\n");
        }
    } while(choice != 7);
}

// Function to deposit money
void deposit(int customer_index) {
    Customer *c = &customers[customer_index];
    float amount;
    
    printf("\n===== Deposit Money =====\n\n");
    printf("Current Balance: Rs. %.2f\n\n", c->balance);
    
    printf("Enter amount to deposit: Rs. ");
    scanf("%f", &amount);
    clear_input_buffer();
    
    if(amount <= 0) {
        printf("\n? Invalid amount!\n");
        return;
    }
    
    c->balance += amount;
    save_data_to_file();
    
    printf("\n? Deposit Successful!\n");
    printf("Amount Deposited: Rs. %.2f\n", amount);
    printf("New Balance: Rs. %.2f\n", c->balance);
}

// Function to withdraw money
void withdraw(int customer_index) {
    Customer *c = &customers[customer_index];
    float amount;
    
    printf("\n===== Withdraw Money =====\n\n");
    printf("Current Balance: Rs. %.2f\n\n", c->balance);
    
    printf("Enter amount to withdraw: Rs. ");
    scanf("%f", &amount);
    clear_input_buffer();
    
    if(amount <= 0) {
        printf("\n? Invalid amount!\n");
        return;
    }
    
    if(amount > c->balance) {
        printf("\n? Insufficient balance!\n");
        printf("Available Balance: Rs. %.2f\n", c->balance);
        return;
    }
    
    c->balance -= amount;
    save_data_to_file();
    
    printf("\n? Withdrawal Successful!\n");
    printf("Amount Withdrawn: Rs. %.2f\n", amount);
    printf("Remaining Balance: Rs. %.2f\n", c->balance);
}

// Function to check balance
void check_balance(int customer_index) {
    Customer *c = &customers[customer_index];
    
    printf("\n");
    printf("+--------------------------------------+\n");
    printf("¦         ACCOUNT BALANCE              ¦\n");
    printf("¦--------------------------------------¦\n");
    printf("¦  Account No: %-23d ¦\n", c->account_number);
    printf("¦  Name: %-29s ¦\n", c->name);
    printf("¦  Balance: Rs. %-22.2f ¦\n", c->balance);
    printf("+--------------------------------------+\n");
}

// Function to transfer money
void transfer_money(int customer_index) {
    Customer *sender = &customers[customer_index];
    int receiver_acc;
    float amount;
    
    printf("\n===== Transfer Money =====\n\n");
    printf("Your Balance: Rs. %.2f\n\n", sender->balance);
    
    printf("Enter Receiver's Account Number: ");
    scanf("%d", &receiver_acc);
    clear_input_buffer();
    
    if(receiver_acc == sender->account_number) {
        printf("\n? Cannot transfer to your own account!\n");
        return;
    }
    
    int receiver_index = find_customer_by_account(receiver_acc);
    
    if(receiver_index == -1) {
        printf("\n? Receiver account not found!\n");
        return;
    }
    
    Customer *receiver = &customers[receiver_index];
    
    if(!receiver->is_active) {
        printf("\n? Receiver account is inactive!\n");
        return;
    }
    
    printf("Receiver Name: %s\n\n", receiver->name);
    
    printf("Enter amount to transfer: Rs. ");
    scanf("%f", &amount);
    clear_input_buffer();
    
    if(amount <= 0) {
        printf("\n? Invalid amount!\n");
        return;
    }
    
    if(amount > sender->balance) {
        printf("\n? Insufficient balance!\n");
        return;
    }
    
    // Confirm transfer
    char confirm;
    printf("\nTransfer Rs. %.2f to %s? (y/n): ", amount, receiver->name);
    scanf("%c", &confirm);
    clear_input_buffer();
    
    if(confirm == 'y' || confirm == 'Y') {
        sender->balance -= amount;
        receiver->balance += amount;
        save_data_to_file();
        
        printf("\n? Transfer Successful!\n");
        printf("Amount Transferred: Rs. %.2f\n", amount);
        printf("Your New Balance: Rs. %.2f\n", sender->balance);
    } else {
        printf("\n? Transfer cancelled.\n");
    }
}

// Function to view profile
void view_profile(int customer_index) {
    Customer *c = &customers[customer_index];
    
    printf("\n===== Your Profile =====\n\n");
    display_customer(c);
}
