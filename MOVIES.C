#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdlib.h>

/* ----------------------
Constants and Defines
---------------------- */
#define MAX_USERS 50
#define MAX_MOVIES 5
#define MAX_SHOWS 50    
#define MAX_BOOKINGS 200
#define ROWS 5
#define COLS 5

/* ----------------------
Structures (UNCHANGED)
---------------------- */

struct User {
    char username[50];
    char password[50];
    char role[10]; /* "User" or "Admin" */
};

struct Movie {
    int id;
    char name[50];
    int price;
};

struct Show {
    int showID;
    int movieID;
    char date[12];     // DD-MM-YYYY
    char time[10];     // HH:MM[AM/PM]
    char seats[ROWS][COLS]; // 'O' available, 'X' booked
};

struct Booking {
    int bookingID;
    char username[50];
    int showID;          
    int seatCount;
    int totalPrice;      
    char seatNames[20][4];
    char paymentStatus[10]; 
};

/* ----------------------
Globals (UNCHANGED)
---------------------- */

struct User users[MAX_USERS];
int userCount = 0;
struct Movie movies[MAX_MOVIES];
int movieCount = 0;
struct Show shows[MAX_SHOWS]; 
int showCount = 0;
int nextMovieId = 1;
int nextShowId = 1;
int bookingCounter = 1;
struct Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;


/* ----------------------
Function declarations 
---------------------- */

// File Handling 
void saveMoviesToFile();
void loadMovies();
void saveShowsToFile();
void loadShows();
void loadUsersFromFile();
void saveUserToFile(struct User u);
void saveAllBookingsToFile();
void loadBookingsFromFile();
void saveBookingToFile(struct Booking b);

// Utility
void clrscr();
void printHeader(char* title); // NEW UI HELPER
int getMovieIndex(int movieID);
int getShowIndex(int showID);

// Menu & Flow
void userMenu();
void adminMenu();
void adminAddMovie(); // MODIFIED
void adminAddShowForMovie();
void adminDeleteMovie();
void adminDeleteShow(); 

// User/Admin Operations
void registerUser(char role[]);
int loginUser(char role[]);
void displayMovies(); 
void displayShows(int movieID); 
void displaySeatMap(int showIndex); 
void bookTicket(char username[]);
void cancelTicket(char username[]);
void viewBookings(char username[], int isAdmin, char* filter_status); 

// --- Internal Helper Function for Adding Show ---
void addShowEntry(int movieID, char* date, char* time);


/* ----------------------
Screen Utility (UPDATED)
---------------------- */
void clrscr() {
    printf("\033[2J\033[1;1H");
}

// NEW: Helper to print a nice header box
void printHeader(char* title) {
    // 56 characters wide content area for consistency
    printf("\n\t+==========================================================+\n");
    printf("\t| %-56s |\n", title);
    printf("\t+==========================================================+\n");
}

/* ----------------------
Utility Functions (UNCHANGED)
---------------------- */

int getMovieIndex(int movieID) {
    int i;
    for (i = 0; i < movieCount; i++) {
        if (movies[i].id == movieID) return i;
    }
    return -1;
}

int getShowIndex(int showID) {
    int i;
    for (i = 0; i < showCount; i++) {
        if (shows[i].showID == showID) return i;
    }
    return -1;
}


/* ----------------------
Main Function (UI UPDATED)
---------------------- */

int main()
{
    // ALL DECLARATIONS AT START
    int choice;
    int index;
    int loggedIn;
    char currentUser[50];
    char role[10];

    /* Initialize / Load */
    loadMovies();
    loadShows();
    loadUsersFromFile();
    loadBookingsFromFile();

    
    do {
        loggedIn = 0; 
        clrscr();

        // --- MAIN MENU UI ---
        printHeader("            MOVIE TICKET BOOKING SYSTEM                   ");
        printf("\t|                                                          |\n");
        printf("\t|   1. User Login / Register                               |\n");
        printf("\t|   2. Admin Login                                         |\n");
        printf("\t|   3. Exit Application                                    |\n");
        printf("\t|                                                          |\n");
        printf("\t+==========================================================+\n");

        printf("\n\tSelect Role: ");
        scanf("%d", &choice);
        while (getchar() != '\n');

        // *** ROLE SELECTION SWITCH ***
        switch (choice) {
            case 1:
                strcpy(role, "User");
                break;
            case 2:
                strcpy(role, "Admin");
                break;
            case 3:
                break; 
            default:
                printf("\t Invalid choice!\n");
                getch();
                continue;
        }
        
        // Exits the main do-while loop if 3 is chosen
        if (choice == 3) {
            break;
        }
        
        // --- Login / Register Menu UI ---
        clrscr();
        printHeader("                   ACCESS CONTROL ");
        printf("\t|  1. Register New Account                                 |\n");
        printf("\t|  2. Login                                                |\n");
        printf("\t+==========================================================+\n");
        printf("\n\tEnter choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n');

        if (choice == 1) {
            registerUser(role);
        } else if (choice == 2) {
            index = loginUser(role);
            if (index != -1) {
                strcpy(currentUser, users[index].username);
                loggedIn = 1;
                printf("\t %s login successful! Welcome %s (%s)\n", role, currentUser, users[index].role);
                getch();

                // --- Logged-In Menu Loop ---
                while (loggedIn) {
                    clrscr();
                    if (strcmp(role, "User") == 0) {
                        userMenu();
                    } else {
                        adminMenu();
                    }

                    printf("\n\tEnter choice: ");
                    scanf("%d", &choice);
                    while (getchar() != '\n');

                    if (strcmp(role, "User") == 0) {
                        // User Sub-Menu Switch
                        switch (choice) {
                            case 1: clrscr(); displayMovies(); getch(); break; 
                            case 2: clrscr(); bookTicket(currentUser); getch(); break; 
                            case 3: clrscr(); cancelTicket(currentUser); getch(); break;
                            case 4: clrscr(); viewBookings(currentUser, 0, "Paid"); getch(); break; 
                            case 5: loggedIn = 0; printf("\tLogged out.\n"); getch(); break;
                            default: printf("\t Invalid choice!\n"); getch();
                        }
                    } else { /* Admin Sub-Menu Switch */
                        switch (choice) {
                            case 1: clrscr(); viewBookings("", 1, "Paid"); getch(); break;
			    case 2: clrscr(); displayMovies(); getch(); break; // Shows movie and linked shows
                            case 3: adminAddMovie(); break; // MODIFIED
			    case 4: adminAddShowForMovie(); break;
                            case 5: adminDeleteShow(); break; 
                            case 6: adminDeleteMovie(); break; 
                            case 7: clrscr(); viewBookings("", 1, "Cancelled"); getch(); break; 
                            case 8: loggedIn = 0; printf("\tLogged out.\n"); getch(); break; 
                            default: printf("\t Invalid choice!\n"); getch();
                        }
                    }
                }
            } else {
                printf("\t Invalid username/password for %s!\n", role);
                getch();
            }
        } else {
            printf("\t Invalid choice!\n");
            getch();
        }

    } while (1); 

    return 0;
}

/* ----------------------
Menus (UI UPDATED)
---------------------- */

void userMenu()
{
    printHeader("                     USER DASHBOARD                       ");
    printf("\t|  1. Browse Movies & Shows                                |\n");
    printf("\t|  2. Book a Ticket (Select Movie, Date & Time)            |\n");
    printf("\t|  3. Cancel Booking                                       |\n");
    printf("\t|  4. View My Active Bookings                              |\n");
    printf("\t|  5. Logout                                               |\n");
    printf("\t+==========================================================+\n");
}

void adminMenu()
{
    printHeader("                     ADMIN DASHBOARD                      ");
    printf("\t|  1. View All Bookings (Active & Cancelled)               |\n");
    printf("\t|  2. Display Current Movies & Shows                       |\n");
    printf("\t|  3. Add New Movie (AND Schedule Shows)                   |\n");
    printf("\t|  4. Add Show for Existing Movie                          |\n");  // NEW
    printf("\t|  5. Delete Show (Specific Date/Time)                     |\n");
    printf("\t|  6. Delete Movie (All Shows)                             |\n");
    printf("\t|  7. View Cancelled Bookings                              |\n");
    printf("\t|  8. Logout                                               |\n");
    printf("\t+==========================================================+\n");
}

/* ----------------------
File Handling (UNCHANGED)
---------------------- */

void saveMoviesToFile()
{
    FILE *fp;
    int i;
    fp = fopen("movies.txt", "w");
    if (!fp) return;

    for (i = 0; i < movieCount; i++) {
        fprintf(fp, "%d %s %d\n", movies[i].id, movies[i].name, movies[i].price);
    }
    fclose(fp);
}

void loadMovies()
{
    FILE *fp;
    int current_movie_count = 0;
    int maxId = 0;
    fp = fopen("movies.txt", "r");

    if (fp) {
        while (current_movie_count < MAX_MOVIES &&
               fscanf(fp, "%d %s %d",
                      &movies[current_movie_count].id,
                      movies[current_movie_count].name,
                      &movies[current_movie_count].price) == 3)
        {
            if (movies[current_movie_count].id > maxId) maxId = movies[current_movie_count].id;
            current_movie_count++;
        }
        fclose(fp);
    }

    movieCount = current_movie_count;
    // Initial Movie for demo if file is empty
    if (movieCount == 0) {
        movies[0].id = nextMovieId++;
        strcpy(movies[0].name, "Chhello_Show");
        movies[0].price = 200;
        movieCount = 1;
        maxId = 1;
        saveMoviesToFile();
    }
    nextMovieId = maxId + 1;
}

void saveShowsToFile()
{
    FILE *fp;
    int i, r, c;
    fp = fopen("shows.txt", "w");
    if (!fp) return;

    for (i = 0; i < showCount; i++) {
        fprintf(fp, "%d %d %s %s ", shows[i].showID, shows[i].movieID, shows[i].date, shows[i].time);
        // Save seat map
        for (r = 0; r < ROWS; r++) {
            for (c = 0; c < COLS; c++) {
                fprintf(fp, "%c", shows[i].seats[r][c]);
            }
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

void loadShows()
{
    FILE *fp;
    int r, c, current_show_count = 0;
    int maxId = 0;

    fp = fopen("shows.txt", "r");
    if (fp) {
        while (current_show_count < MAX_SHOWS &&
               fscanf(fp, "%d %d %s %s",
                      &shows[current_show_count].showID,
                      &shows[current_show_count].movieID,
                      shows[current_show_count].date,
                      shows[current_show_count].time) == 4)
        {
            // Load seat map
            for (r = 0; r < ROWS; r++) {
                for (c = 0; c < COLS; c++) {
                    do {
                        fscanf(fp, "%c", &shows[current_show_count].seats[r][c]);
                    } while (shows[current_show_count].seats[r][c] == '\n' || shows[current_show_count].seats[r][c] == ' ');
                }
            }

            if (shows[current_show_count].showID > maxId) maxId = shows[current_show_count].showID;
            current_show_count++;
        }
        fclose(fp);
    }

    showCount = current_show_count;

    // Initial Show for demo if file is empty and a movie exists
    if (showCount == 0 && movieCount > 0) {
        int r_init, c_init; 
        shows[0].showID = nextShowId++;
        shows[0].movieID = movies[0].id;
        strcpy(shows[0].date, "01-12-2025");
        strcpy(shows[0].time, "10:00AM");
        for (r_init = 0; r_init < ROWS; r_init++)
            for (c_init = 0; c_init < COLS; c_init++)
                shows[0].seats[r_init][c_init] = 'O';
        showCount = 1;
        maxId = 1;
        saveShowsToFile();
    }
    nextShowId = maxId + 1;
}

/* ----------------------
Admin Movie/Show Management Functions (MODIFIED adminAddMovie)
---------------------- */

// --- Internal Helper Function (UNCHANGED) ---
void addShowEntry(int movieID, char* date, char* time)
{
    // ALL DECLARATIONS AT START
    int r, c;

    if (showCount >= MAX_SHOWS) {
        printf("\tWarning: Maximum total show limit reached! Cannot add this show.\n");
        return;
    }

    // Create New Show
    shows[showCount].showID = nextShowId++;
    shows[showCount].movieID = movieID;
    strcpy(shows[showCount].date, date);
    strcpy(shows[showCount].time, time);

    // Initialize seats
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            shows[showCount].seats[r][c] = 'O';

    showCount++;
    printf("\t   -> Show Added (ID: %d) on %s at %s\n", shows[showCount-1].showID, date, time);
}


void adminAddMovie()
{
    // ALL DECLARATIONS AT START
    char name[50], temp[10];
    int price;
    int i;
    
    // User-requested limits
    int days_to_schedule; // How many days admin wants to add (Max 3)
    int shows_per_day;    // How many shows admin wants to add for a specific day (Max 5)

    // Loop counters
    int day_count;        // The current day being scheduled (1 to days_to_schedule)
    int show_count;       // The current show being scheduled (1 to shows_per_day)
    int total_shows = 0;  // Total shows added for the new movie
    int newMovieId;       // To hold the ID of the newly added movie
    
    // Variables for collecting date/time inputs
    char date_input[12];
    char time_input[10];


    clrscr();
    printHeader("   ADD NEW MOVIE & SCHEDULE SHOWS   ");

    if (movieCount >= MAX_MOVIES) {
        printf("\n\t Maximum movie limit reached (%d)! Cannot add new movie.\n", MAX_MOVIES);
        getch();
        return;
    }

    // --- Step 1: Add Movie Details (UNCHANGED) ---
    printf("\tEnter Movie Name (Spaces replaced by '_'): ");
    gets(name); 
    for(i=0; i < strlen(name); i++) {
        if(name[i] == ' ') name[i] = '_';
    }

    printf("\tEnter Base Ticket Price: ");
    gets(temp);
    price = atoi(temp);

    if (price <= 0) {
        printf("\t Invalid price. Movie not added.\n");
        getch();
        return;
    }

    // Save Movie
    movies[movieCount].id = nextMovieId++;
    newMovieId = movies[movieCount].id; // Capture new ID
    strcpy(movies[movieCount].name, name);
    movies[movieCount].price = price;
    movieCount++;
    saveMoviesToFile();

    printf("\n\t Movie '%s' (ID: %d, Price: %d) added successfully! Now scheduling shows...\n", name, newMovieId, price);

    // --- Step 2: Dynamically Ask for Days ---
    printf("\n\t--- Schedule Configuration (Max 3 Days) ---\n");
    printf("\tHow many **days** do you want to schedule shows for (1 to 3)? ");
    gets(temp);
    days_to_schedule = atoi(temp);
    
    if (days_to_schedule < 1 || days_to_schedule > 3) {
        printf("\t Invalid day count (%d). Scheduling set to 1 day only.\n", days_to_schedule);
        days_to_schedule = 1;
    }

    // --- Step 3: Loop through requested days ---
    for (day_count = 1; day_count <= days_to_schedule; day_count++) {
        
        printf("\n\t--- Scheduling Shows for Day %d of %d ---\n", day_count, days_to_schedule);
        printf("\tEnter Date for Day %d (DD-MM-YYYY): ", day_count);
        scanf("%s", date_input);
        while (getchar() != '\n');

        // Dynamically Ask for Shows for THIS day
        printf("\tHow many **shows** do you want to schedule for %s (1 to 5)? ", date_input);
        gets(temp);
        shows_per_day = atoi(temp);
        
        if (shows_per_day < 1 || shows_per_day > 5) {
            printf("\t Invalid show count (%d). Scheduling set to 1 show for this date.\n", shows_per_day);
            shows_per_day = 1;
        }

        // Loop through requested shows for the current day
        for (show_count = 1; show_count <= shows_per_day; show_count++) {
             if (showCount >= MAX_SHOWS) {
                printf("\t Maximum total show limit reached! Cannot add more shows.\n");
                // Stop all scheduling if total limit is reached
                day_count = days_to_schedule; 
                break; 
            }

            printf("\tShow %d of %d - Enter Time (e.g., 10:00AM): ", show_count, shows_per_day);
            scanf("%s", time_input);
            while (getchar() != '\n');
            
            // Add the show using the helper function
            addShowEntry(newMovieId, date_input, time_input);
            total_shows++;
        }
    }


    saveShowsToFile(); // Save all new shows
    printf("\n\t All scheduled shows have been saved! Total shows added: %d. Press any key.", total_shows);
    getch();
}

void adminAddShowForMovie()
{
    int movieID, movieIndex;
    char date_input[12];
    char time_input[10];
    char temp[10];

    int days_to_schedule;     // max 3
    int shows_per_day;        // max 5
    int day_count;
    int show_count;
    int total_added = 0;

    clrscr();
    printHeader("     ADD NEW SHOWS FOR EXISTING MOVIE     ");

    displayMovies();

    if (movieCount == 0) {
        printf("\n\tNo movies available.\n");
        getch();
        return;
    }

    printf("\n\tEnter Movie ID to add shows: ");
    scanf("%d", &movieID);
    while (getchar() != '\n');

    movieIndex = getMovieIndex(movieID);

    if (movieIndex == -1) {
        printf("\t Invalid Movie ID!\n");
        getch();
        return;
    }

    printf("\n\tHow many DAYS do you want to add shows for? (1-3): ");
    gets(temp);
    days_to_schedule = atoi(temp);

    if (days_to_schedule < 1 || days_to_schedule > 3) {
        printf("\t Invalid! Using default 1 day.\n");
        days_to_schedule = 1;
    }

    for (day_count = 1; day_count <= days_to_schedule; day_count++)
    {
        printf("\n\tEnter Date %d (DD-MM-YYYY): ", day_count);
        scanf("%s", date_input);
        while (getchar() != '\n');

        printf("\tHow many SHOWS on %s? (1-5): ", date_input);
        gets(temp);
        shows_per_day = atoi(temp);

        if (shows_per_day < 1 || shows_per_day > 5) {
            printf("\t Invalid! Using default 1 show.\n");
            shows_per_day = 1;
        }

        for (show_count = 1; show_count <= shows_per_day; show_count++)
        {
            if (showCount >= MAX_SHOWS) {
                printf("\t Cannot add more shows, max limit reached.\n");
                getch();
                saveShowsToFile();
                return;
            }

            printf("\tEnter time for Show %d (e.g., 10:00AM): ", show_count);
            scanf("%s", time_input);
            while (getchar() != '\n');

            addShowEntry(movieID, date_input, time_input);
            total_added++;
        }
    }

    saveShowsToFile();

    printf("\n\t Successfully added %d new shows!\n", total_added);
    getch();
}



void adminDeleteShow()
{
    // ALL DECLARATIONS AT START
    int deleteID;
    int foundIndex = -1;
    int i;
    int j; 
    char confirm;

    clrscr();
    printHeader("      DELETE SHOW WIZARD      ");
    printf("\n\tList of All Active Shows:\n");

    // Display All Shows in table format
    printf("\t+--------+------------------+------------+-----------+\n");
    printf("\t| Show ID| Movie            | Date       | Time      |\n");
    printf("\t+--------+------------------+------------+-----------+\n");
    for(i = 0; i < showCount; i++) {
        int movieIndex = getMovieIndex(shows[i].movieID);
        char display_name[50];
        if(movieIndex == -1) {
            strcpy(display_name, "Movie Deleted");
        } else {
            strcpy(display_name, movies[movieIndex].name);
            for(j=0; j < strlen(display_name); j++) { if(display_name[j] == '_') display_name[j] = ' '; }
        }
        
        printf("\t| %-6d | %-16s | %-10s | %-9s |\n",
               shows[i].showID, display_name, shows[i].date, shows[i].time);
    }
    printf("\t+--------+------------------+------------+-----------+\n");

    printf("\n\tEnter Show ID to delete: ");
    scanf("%d", &deleteID);
    while (getchar() != '\n');

    foundIndex = getShowIndex(deleteID);

    if (foundIndex == -1) {
        printf("\t Show ID %d not found!\n", deleteID);
        getch();
        return;
    }

    printf("\tConfirm delete Show ID %d? (y/n): ", deleteID);
    confirm = getch();

    if (confirm == 'y' || confirm == 'Y') {
        for (j = foundIndex; j < showCount - 1; j++) {
            shows[j] = shows[j+1];
        }
        showCount--;
        saveShowsToFile();
        printf("\n\t Show ID %d deleted successfully!\n", deleteID);
    } else {
        printf("\n\tDeletion cancelled.\n");
    }
    getch();
}


void adminDeleteMovie()
{
    // ALL DECLARATIONS AT START
    int i;
    int deleteID;
    int foundIndex = -1;
    int j;
    int k;
    char confirm;

    clrscr();
    printHeader("      DELETE MOVIE WIZARD     ");
    printf("\n\t--- Delete Movie (and ALL its Shows) ---\n");
    displayMovies();

    if (movieCount == 0) {
        printf("\tNo movies to delete.\n");
        getch();
        return;
    }

    printf("\n\tEnter Movie ID to delete ( WARNING: Deletes all linked shows): ");
    scanf("%d", &deleteID);
    while (getchar() != '\n');

    foundIndex = getMovieIndex(deleteID);

    if (foundIndex == -1) {
        printf("\t Movie ID %d not found!\n", deleteID);
        getch();
        return;
    }

    printf("\tAre you sure you want to delete movie '%s' (ID: %d)? (y/n): ", movies[foundIndex].name, deleteID);
    confirm = getch();

    if (confirm == 'y' || confirm == 'Y') {
        // 1. Delete all associated shows
        for (i = 0; i < showCount; ) {
            if (shows[i].movieID == deleteID) {
                for (k = i; k < showCount - 1; k++) {
                    shows[k] = shows[k+1];
                }
                showCount--;
            } else {
                i++;
            }
        }
        saveShowsToFile();

        // 2. Delete the movie entry
        for (j = foundIndex; j < movieCount - 1; j++) {
            movies[j] = movies[j+1];
        }
        movieCount--;
        saveMoviesToFile();

        printf("\n\t Movie and all associated shows deleted successfully!\n");
    } else {
        printf("\n\tDeletion cancelled.\n");
    }
    getch();
}


/* ----------------------
Display Functions (UI UPDATED)
---------------------- */

void displayMovies()
{
    // ALL DECLARATIONS AT START
    int i, j, k; 
    int show_found;
    
    printf("\n\t+================================================+\n");
    printf("\t| ID | Movie Name                     | Price      |\n");
    printf("\t+================================================+\n");
    
    if (movieCount == 0) {
        printf("\t| [ No Movies Available ]                        |\n");
        printf("\t+------------------------------------------------+\n");
        return;
    }

    for (i = 0; i < movieCount; i++) {
        // Prepare movie display name
        char display_name[50];
        strcpy(display_name, movies[i].name);
        for(j=0; j < strlen(display_name); j++) {
            if(display_name[j] == '_') display_name[j] = ' ';
        }
        
        // Ensure name fits
        display_name[28] = '\0'; 

        printf("\t| %-2d | %-28s | Rs. %-4d |\n", movies[i].id, display_name, movies[i].price);
        printf("\t+------------------------------------------------+\n");
        
        // --- Display Associated Shows ---
        show_found = 0;
        printf("\t| Shows:                                         |\n");
        for (k = 0; k < showCount; k++) {
            if (shows[k].movieID == movies[i].id) {
                printf("\t|  > ID:%-3d %-10s %-9s                       |\n", shows[k].showID, shows[k].date, shows[k].time);
                show_found = 1;
            }
        }
        if (!show_found) {
            printf("\t|  [ No active shows scheduled. ]                |\n");
        }
        printf("\t+------------------------------------------------+\n");
    }
}


void displayShows(int movieID)
{
    // ALL DECLARATIONS AT START
    int i; 
    int found = 0;
    int movieIndex = getMovieIndex(movieID);

    if (movieIndex == -1) return;

    clrscr();
    printHeader("      SELECT A SHOW TIME      ");
    printf("\tMovie: %s | Price: %d\n", movies[movieIndex].name, movies[movieIndex].price);
    printf("\t+---------+------------+-------------+\n");
    printf("\t| Show ID | Date       | Time        |\n");
    printf("\t+---------+------------+-------------+\n");

    for (i = 0; i < showCount; i++) {
        if (shows[i].movieID == movieID) {
            printf("\t| %-7d | %-10s | %-11s |\n", shows[i].showID, shows[i].date, shows[i].time);
            found = 1;
        }
    }
    printf("\t+---------+------------+-------------+\n");

    if (!found) {
        printf("\n\tNo shows available for this movie.\n");
    }
}


void displaySeatMap(int showIndex)
{
    int r, c;

    if (showIndex < 0 || showIndex >= showCount) {
        printf("\tInvalid show selection.\n");
        return;
    }

    printf("\n\t+=================================+\n");
    printf("\t|     S E A T   M A P             |\n");
    printf("\t+=================================+\n");
    printf("\t| O=Available, X=Booked           |\n");
    printf("\t+---------------------------------+\n");

    printf("\t         1 2 3 4 5 \n");
    printf("\t       +-----------\n");

    for (r = 0; r < ROWS; r++) {
        printf("\t     %c |", 'A' + r);
        for (c = 0; c < COLS; c++)
            printf("%c ", shows[showIndex].seats[r][c]);
        printf("\n");
    }
    printf("\t       +-----------\n");
    printf("\t         S C R E E N\n");
    printf("\t+---------------------------------+\n");
}

/* ----------------------
Booking (UI UPDATED)
---------------------- */

void bookTicket(char username[])
{
    // ALL DECLARATIONS AT START
    int i;
    int movieID_local;
    int showID_local;
    int showIndex;
    int seats;
    int row;
    int col;
    int seatCount;
    int movieIndex;
    int total_price = 0; 
    char temp[10];
    char bookedSeats[20][4];
    char mobile[20];
    char gpay[50];
    struct Booking b;
	 int padding = 34 - (seatCount * 3) - 1; // Approx 3 chars per seat + 1 space
	 int p;
    

    // --- Step 1: Select Movie ---
    clrscr();
    displayMovies();
    printf("\n\tEnter Movie ID: ");
    scanf("%d", &movieID_local);
    while (getchar() != '\n');

    movieIndex = getMovieIndex(movieID_local);
    if (movieIndex == -1) {
        printf("\t Invalid Movie ID!\n");
        return;
    }

    // --- Step 2: Select Show (Date/Time) ---
    displayShows(movieID_local); // Shows available dates/times for the selected movie
    printf("\n\tEnter Show ID (from above list): ");
    scanf("%d", &showID_local);
    while (getchar() != '\n');

    showIndex = getShowIndex(showID_local);
    if (showIndex == -1) {
        printf("\t Invalid Show ID!\n");
        return;
    }

    // --- Step 3: Select Seats ---
    clrscr();
    printf("\n\tBooking Show: %s on %s at %s | Price per Ticket: %d\n",
           movies[movieIndex].name, shows[showIndex].date, shows[showIndex].time, movies[movieIndex].price);
    displaySeatMap(showIndex);

    printf("\n\tEnter number of seats: ");
    scanf("%d", &seats);
    while (getchar() != '\n');

    seatCount = 0;
    for (i = 0; i < seats; i++) {
        printf("\tEnter seat %d (Ex: A1): ", i + 1);
        gets(temp);

        if (strlen(temp) < 2) {
            printf("\tInvalid seat format! Try again.\n");
            i--;
            continue;
        }

        row = temp[0] - 'A';
        col = temp[1] - '1';

        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
            printf("\tInvalid seat position! Try again.\n");
            i--;
            continue;
        }

        if (shows[showIndex].seats[row][col] == 'X') {
            printf("\tSeat already booked! Try again.\n");
            i--;
            continue;
        }

        shows[showIndex].seats[row][col] = 'X';
        strcpy(bookedSeats[seatCount], temp);
        seatCount++;
    }

    total_price = seatCount * movies[movieIndex].price;


    /* Payment prompt UI */
    {
        char ch;
        printf("\n\t+---------------------------------------+\n");
        printf("\t| Total Price: Rs. %-20d  |\n", total_price);
        printf("\t+---------------------------------------+\n");
        printf("\tPress 'n' to proceed for Payment: ");
        ch = getch();

        if (ch != 'n' && ch != 'N') {
            // Revert seat booking if cancelled
            for (i = 0; i < seatCount; i++) {
                row = bookedSeats[i][0] - 'A';
                col = bookedSeats[i][1] - '1';
                if (row >= 0 && row < ROWS && col >= 0 && col < COLS)
                    shows[showIndex].seats[row][col] = 'O';
            }
            saveShowsToFile();
            printf("\n\t Payment Cancelled! Seats not booked.\n");
            return;
        }
    }

    printf("\n\tEnter Mobile Number (10 digits): ");
    gets(mobile);

    /* Mobile validation */
    {
        int validMobile = 1;
        int len = strlen(mobile);
        int k;

        if (len != 10) validMobile = 0;
        for (k = 0; k < len; k++) {
            if (mobile[k] < '0' || mobile[k] > '9') {
                validMobile = 0; break;
            }
        }
        if (!validMobile) {
            printf("\t Invalid Mobile Number! Must be 10 digits only. Booking Cancelled.\n");
            // Revert seats
            for (i = 0; i < seatCount; i++) {
                row = bookedSeats[i][0] - 'A';
                col = bookedSeats[i][1] - '1';
                if (row >= 0 && row < ROWS && col >= 0 && col < COLS)
                    shows[showIndex].seats[row][col] = 'O';
            }
            saveShowsToFile();
            return;
        }
    }

    printf("\tEnter GPay ID (any value accepted): ");
    gets(gpay);

    // Save
    b.bookingID = bookingCounter++;
    strcpy(b.username, username);
    b.showID = showID_local;
    b.seatCount = seatCount;
    b.totalPrice = total_price; // Save total price
    strcpy(b.paymentStatus, "Paid");
    for (i = 0; i < seatCount; i++)
        strcpy(b.seatNames[i], bookedSeats[i]);

    bookings[bookingCount] = b;
    bookingCount++;
    saveBookingToFile(b);
    saveShowsToFile(); // Save updated seat map
    
    // RECEIPT UI
    clrscr();
    printHeader("          PAYMENT SUCCESSFUL!         ");
    printf("\t+--------------------------------------------------+\n");
    printf("\t| Booking ID  : %-33d |\n", b.bookingID);
    printf("\t| Movie       : %-33s |\n", movies[movieIndex].name);
    printf("\t| Date & Time : %s @ %-21s |\n", shows[showIndex].date, shows[showIndex].time);
    printf("\t| Seats       : ");
    
    for (i = 0; i < seatCount; i++) {
        printf("%s ", bookedSeats[i]);
    }
    // Add padding to close the line in the box
    if (padding < 0) padding = 0;
    for(p=0; p<padding; p++) printf(" ");
    printf("|\n");

    printf("\t| Amount Paid : Rs. %-29d |\n", total_price);
    printf("\t| Mobile No.  : %-33s |\n", mobile);
    printf("\t| Status      : %-33s |\n", b.paymentStatus);
    printf("\t+==================================================+\n");
    getch();
}


/* ----------------------
Cancel Booking (UI UPDATED)
---------------------- */

void cancelTicket(char username[])
{
    // ALL DECLARATIONS AT START
    int i;
    int foundIndex = -1;
    int bID;
    char confirm;

    // Show only Active bookings to the user
    viewBookings(username, 0, "Paid");

    printf("\n\tEnter Booking ID to cancel: ");
    scanf("%d", &bID);
    while (getchar() != '\n');

    for (i = 0; i < bookingCount; i++) {
        // Find booking by ID, username, and confirm it's not already cancelled
        if (bookings[i].bookingID == bID && strcmp(bookings[i].username, username) == 0 && strcmp(bookings[i].paymentStatus, "Paid") == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        printf("\n\tConfirm Cancel (y/n): ");
        confirm = getch();

        if (confirm == 'y' || confirm == 'Y') {
            int j;
            int r;
            int c;
            int showIndex_local;
            int bookingID_temp = bookings[foundIndex].bookingID;

            showIndex_local = getShowIndex(bookings[foundIndex].showID);

            // 1. Reset seats on the specific show
            if (showIndex_local != -1) {
                for (j = 0; j < bookings[foundIndex].seatCount; j++) {
                    r = bookings[foundIndex].seatNames[j][0] - 'A';
                    c = bookings[foundIndex].seatNames[j][1] - '1';
                    if (r >= 0 && r < ROWS && c >= 0 && c < COLS)
                        shows[showIndex_local].seats[r][c] = 'O';
                }
                saveShowsToFile(); // Save updated seat map
            }

            // 2. Update status in memory
            strcpy(bookings[foundIndex].paymentStatus, "Cancelled");

            // 3. Save ALL bookings to file (rewriting with the new 'Cancelled' status)
            saveAllBookingsToFile();

            // Confirmation UI
            printf("\n\n\t+==========================================================+\n");
            printf("\t|  Booking ID %-4d Cancelled Successfully! (Refund Processed) |\n", bookingID_temp);
            printf("\t+==========================================================+\n");
        } else {
            printf("\n\tCancellation operation aborted.\n");
        }
    } else {
        printf("\n\t Booking ID not found or already cancelled.\n");
    }
    getch();
}

/* ----------------------
View Bookings (UI UPDATED)
---------------------- */

void viewBookings(char username[], int isAdmin, char* filter_status)
{
    // ALL DECLARATIONS AT START
    int i;
    int j;
    int s;
    int showIndex;
    int movieIndex;
    int found = 0;
    char temp_movie_name[50];
    int price;
    char seats_list[100]; 
	char movie_name[30]; // Increased size slightly for safety
    char show_date[12];
    char show_time[10];

    // Set Header Title
    char title[50];
    if (strcmp(filter_status, "Any") == 0) strcpy(title, "ALL BOOKINGS");
    else if (strcmp(filter_status, "Paid") == 0) strcpy(title, "ACTIVE BOOKINGS (PAID)");
    else if (strcmp(filter_status, "Cancelled") == 0) strcpy(title, "CANCELLED BOOKINGS");
    else strcpy(title, "BOOKING HISTORY");

    printHeader(title);
    
    // --- New Header Format ---
    printf("\t+------+--------------+------------+-----------+-----------+--------------+-------+----------+\n");
    printf("\t| ID   | User         | Movie Name | Show Date | Show Time | Seats Booked | Price | Status   |\n");
    printf("\t+------+--------------+------------+-----------+-----------+--------------+-------+----------+\n");


    for (i = 0; i < bookingCount; i++) {
        // Reset dynamic details for current row
        strcpy(movie_name, "N/A");
        strcpy(show_date, "N/A");
        strcpy(show_time, "N/A");

        // 1. Filter by Status (unless filter_status is "Any")
        if (strcmp(filter_status, "Any") != 0 && strcmp(bookings[i].paymentStatus, filter_status) != 0) {
            continue;
        }

        // 2. Filter by User (only for non-admin)
        if (!isAdmin && strcmp(bookings[i].username, username) != 0) {
            continue;
        }

        // --- Fetch Show/Movie Details ---
        showIndex = getShowIndex(bookings[i].showID);
        price = bookings[i].totalPrice; 

        if (showIndex != -1) {
            movieIndex = getMovieIndex(shows[showIndex].movieID);
            if (movieIndex != -1) {
                // Get Movie Name
                strcpy(temp_movie_name, movies[movieIndex].name);
                for(j=0; j < strlen(temp_movie_name); j++) {
                    if(temp_movie_name[j] == '_') temp_movie_name[j] = ' ';
                }
                strncpy(movie_name, temp_movie_name, 10); movie_name[10] = '\0'; // Crop name for table
                
                // Get Date and Time
                strcpy(show_date, shows[showIndex].date);
                strcpy(show_time, shows[showIndex].time);
            }
        }
        
        // Combine Seats into a single string
        seats_list[0] = '\0'; // Initialize empty
        for (s = 0; s < bookings[i].seatCount; s++) {
            strcat(seats_list, bookings[i].seatNames[s]);
            strcat(seats_list, " ");
        }
        seats_list[12] = '\0'; // Ensure it fits the column

        // --- Print Row with better formatting ---
        printf("\t| %-4d | %-12s | %-10s | %-9s | %-9s | %-12s | %-5d | %-8s |\n", 
            bookings[i].bookingID, 
            bookings[i].username, 
            movie_name, 
            show_date, 
            show_time, 
            seats_list, 
            price, 
            bookings[i].paymentStatus
        );

        found = 1;

    }
    printf("\t+------+--------------+------------+-----------+-----------+--------------+-------+----------+\n");

    if (!found) {
        printf("\t| [ No bookings found matching the criteria. ]                                                            |\n");
        printf("\t+--------------------------------------------------------------------------------------------------------+\n");
    }
}


/* ----------------------
Users & Bookings File Handling (UNCHANGED)
---------------------- */

void loadUsersFromFile()
{
    FILE *fp;
    struct User u;
    userCount = 0;

    fp = fopen("users.txt", "r");
    if (!fp) return;

    while (fscanf(fp, "%s %s %s", u.username, u.password, u.role) == 3) {
        users[userCount] = u;
        userCount++;
        if (userCount >= MAX_USERS) break;
    }
    fclose(fp);
}

void saveUserToFile(struct User u)
{
    FILE *fp;
    fp = fopen("users.txt", "a");
    if (!fp) return;
    fprintf(fp, "%s %s %s\n", u.username, u.password, u.role);
    fclose(fp);
}

void registerUser(char role[])
{
    // Implementation remains the same
    int i;
    char username[50];
    char password[50];
    struct User u;

    clrscr();
    printHeader("   REGISTRATION   ");

    if (userCount >= MAX_USERS) {
        printf("\tUser limit reached!\n");
        getch();
        return;
    }

    printf("\tEnter username: ");
    gets(username);
    printf("\tEnter password: ");
    gets(password);

    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].role, role) == 0) {
            printf("\tUsername already exists for role %s!\n", role);
            getch();
            return;
        }
    }

    strcpy(u.username, username);
    strcpy(u.password, password);
    strcpy(u.role, role);
    users[userCount] = u;
    userCount++;
    saveUserToFile(u);

    printf("\t %s registration successful!\n", role);
    getch();
}

int loginUser(char role[])
{
    // Implementation remains the same
    int i;
    char username[50];
    char password[50];

    clrscr();
    printHeader("      LOGIN       ");

    printf("\tEnter username: ");
    gets(username);
    printf("\tEnter password: ");
    gets(password);

    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0 && strcmp(users[i].role, role) == 0)
            return i;
    }
    return -1;
}

void saveAllBookingsToFile()
{
    FILE *fp;
    int i;
    int j;
    fp = fopen("bookings.txt", "w"); // Overwrite
    if (!fp) return;

    for (i = 0; i < bookingCount; i++) {
        fprintf(fp, "%d %s %d %d %d ",
            bookings[i].bookingID,
            bookings[i].username,
            bookings[i].showID,
            bookings[i].seatCount,
            bookings[i].totalPrice 
        );
        for (j = 0; j < bookings[i].seatCount; j++)
            fprintf(fp, "%s ", bookings[i].seatNames[j]);

        fprintf(fp, "%s\n", bookings[i].paymentStatus);
    }
    fclose(fp);
}


void loadBookingsFromFile()
{
    FILE *fp;
    struct Booking b;
    int i;
    int j;
    int showIndex;
    int r;
    int c;
    bookingCount = 0;
    bookingCounter = 1;

    fp = fopen("bookings.txt", "r");
    if (!fp) return;

    while (fscanf(fp, "%d %s %d %d %d",
        &b.bookingID,
        b.username,
        &b.showID,
        &b.seatCount,
        &b.totalPrice 
    ) == 5)
    {
        for (i = 0; i < b.seatCount; i++) {
            fscanf(fp, "%s", b.seatNames[i]);
        }
        fscanf(fp, "%s", b.paymentStatus);

        /* store booking */
        bookings[bookingCount] = b;
        bookingCount++;

        if (b.bookingID >= bookingCounter)
            bookingCounter = b.bookingID + 1;

        /* ONLY mark seats as booked if status is "Paid" (Active) */
        if (strcmp(b.paymentStatus, "Paid") == 0) {
            showIndex = getShowIndex(b.showID);

            if (showIndex != -1) {
                for (j = 0; j < b.seatCount; j++) {
                    r = b.seatNames[j][0] - 'A';
                    c = b.seatNames[j][1] - '1';
                    if (r >= 0 && r < ROWS && c >= 0 && c < COLS)
                        shows[showIndex].seats[r][c] = 'X'; // Mark seat on the specific show
                }
            }
        }

        if (bookingCount >= MAX_BOOKINGS) break;
    }
    fclose(fp);
}

void saveBookingToFile(struct Booking b)
{
    FILE *fp;
    int i;
    fp = fopen("bookings.txt", "a");
    if (!fp) return;

    fprintf(fp, "%d %s %d %d %d ", b.bookingID, b.username, b.showID, b.seatCount, b.totalPrice);
    for (i = 0; i < b.seatCount; i++)
        fprintf(fp, "%s ", b.seatNames[i]);
    fprintf(fp, "%s\n", b.paymentStatus);
    fclose(fp);
}