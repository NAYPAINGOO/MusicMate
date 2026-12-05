#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME 60
#define MAX_TEXT 40
#define MAX_PLAYLIST 100
#define PROFILE_FILE "user_profile.txt"
#define PLAYLIST_FILE "playlist.txt"
#define FEEDBACK_FILE "feedback.txt"

typedef struct {
    int id;
    const char *title;
    const char *artist;
    const char *genre;
    const char *mood;
    const char *language;
    int likes;
    int dislikes;
} Song;

typedef struct {
    char username[MAX_NAME];
    char genre[MAX_TEXT];
    char mood[MAX_TEXT];
    char language[MAX_TEXT];
    char artist[MAX_NAME];
} UserProfile;

static Song songs[] = {
    {1,  "Shake It Off",          "Taylor Swift",          "Pop",       "Happy",     "English",     0, 0},
    {2,  "Levitating",            "Dua Lipa",              "Pop",       "Happy",     "English",     0, 0},
    {3,  "Someone Like You",      "Adele",                 "Pop",       "Sad",       "English",     0, 0},
    {4,  "Perfect",               "Ed Sheeran",            "Pop",       "Relaxed",   "English",     0, 0},
    {5,  "Believer",              "Imagine Dragons",       "Rock",      "Energetic", "English",     0, 0},
    {6,  "Counting Stars",        "OneRepublic",           "Pop",       "Energetic", "English",     0, 0},
    {7,  "Hanya Rindu",           "Andmesh",               "Pop",       "Sad",       "Indonesian",  0, 0},
    {8,  "Satu Bulan",            "Bernadya",              "Pop",       "Sad",       "Indonesian",  0, 0},
    {9,  "Dynamite",              "BTS",                   "K-Pop",     "Happy",     "Korean",      0, 0},
    {10, "Ditto",                 "NewJeans",              "K-Pop",     "Relaxed",   "Korean",      0, 0},
    {11, "Love Scenario",         "iKON",                  "K-Pop",     "Happy",     "Korean",      0, 0},
    {12, "Kau Ilhamku",           "Man Bai",               "Pop",       "Relaxed",   "Malay",       0, 0},
    {13, "Patah Seribu",          "Shila Amzah",           "Pop",       "Sad",       "Malay",       0, 0},
    {14, "Gemuruh",               "Faizal Tahir",          "Pop",       "Energetic", "Malay",       0, 0},
    {15, "Blue Bossa",            "Kenny Dorham",          "Jazz",      "Relaxed",   "Instrumental",0, 0},
    {16, "Clair de Lune",         "Claude Debussy",        "Classical", "Focus",     "Instrumental",0, 0},
    {17, "Lose Yourself",         "Eminem",                "Hip-Hop",   "Energetic", "English",     0, 0},
    {18, "Best Part",             "Daniel Caesar ft. H.E.R.","R&B",      "Relaxed",   "English",     0, 0},
    {19, "Just the Way You Are",  "Bruno Mars",            "Pop",       "Happy",     "English",     0, 0},
    {20, "Numb",                  "Linkin Park",           "Rock",      "Sad",       "English",     0, 0}
};

#define SONG_COUNT ((int)(sizeof(songs) / sizeof(songs[0])))

static const char *genres[] = {
    "Any", "Pop", "Rock", "R&B", "Hip-Hop", "Jazz", "Classical", "K-Pop"
};
static const char *moods[] = {
    "Any", "Happy", "Sad", "Relaxed", "Energetic", "Focus"
};
static const char *languages[] = {
    "Any", "English", "Malay", "Indonesian", "Korean", "Instrumental"
};

static void strip_newline(char *text) {
    size_t length = strlen(text);
    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        text[length - 1] = '\0';
        length--;
    }
}

static void read_line(const char *prompt, char *buffer, size_t size) {
    size_t length;
    int ch;

    if (prompt != NULL) {
        printf("%s", prompt);
    }

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard characters beyond the input buffer. */
        }
    }
    strip_newline(buffer);
}

static int read_integer(const char *prompt) {
    char buffer[100];
    char *end;
    long value;

    read_line(prompt, buffer, sizeof(buffer));
    value = strtol(buffer, &end, 10);

    if (buffer[0] == '\0' || end == buffer) {
        return -1;
    }

    while (*end != '\0' && isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0' || value < -2147483647L || value > 2147483647L) {
        return -1;
    }

    return (int)value;
}

static int read_integer_in_range(const char *prompt, int minimum, int maximum) {
    int value;

    while (1) {
        value = read_integer(prompt);
        if (value >= minimum && value <= maximum) {
            return value;
        }
        printf("Please enter a number from %d to %d.\n", minimum, maximum);
    }
}

static int equals_ignore_case(const char *first, const char *second) {
    while (*first != '\0' && *second != '\0') {
        if (tolower((unsigned char)*first) != tolower((unsigned char)*second)) {
            return 0;
        }
        first++;
        second++;
    }
    return *first == '\0' && *second == '\0';
}

static void choose_preference(const char *heading, const char *options[], int count,
                              char *destination, size_t destination_size) {
    int i;
    int choice;

    printf("\n%s\n", heading);
    for (i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, options[i]);
    }

    choice = read_integer_in_range("Choose an option: ", 1, count);
    snprintf(destination, destination_size, "%s", options[choice - 1]);
}

static Song *find_song(int id) {
    int i;
    for (i = 0; i < SONG_COUNT; i++) {
        if (songs[i].id == id) {
            return &songs[i];
        }
    }
    return NULL;
}

static int playlist_contains(const int playlist[], int playlist_count, int song_id) {
    int i;
    for (i = 0; i < playlist_count; i++) {
        if (playlist[i] == song_id) {
            return 1;
        }
    }
    return 0;
}

static int load_profile(UserProfile *profile) {
    FILE *file = fopen(PROFILE_FILE, "r");

    if (file == NULL) {
        return 0;
    }

    if (fgets(profile->username, sizeof(profile->username), file) == NULL ||
        fgets(profile->genre, sizeof(profile->genre), file) == NULL ||
        fgets(profile->mood, sizeof(profile->mood), file) == NULL ||
        fgets(profile->language, sizeof(profile->language), file) == NULL ||
        fgets(profile->artist, sizeof(profile->artist), file) == NULL) {
        fclose(file);
        return 0;
    }

    strip_newline(profile->username);
    strip_newline(profile->genre);
    strip_newline(profile->mood);
    strip_newline(profile->language);
    strip_newline(profile->artist);
    fclose(file);
    return 1;
}

static void save_profile(const UserProfile *profile) {
    FILE *file = fopen(PROFILE_FILE, "w");

    if (file == NULL) {
        printf("Warning: Could not save the user profile.\n");
        return;
    }

    fprintf(file, "%s\n%s\n%s\n%s\n%s\n",
            profile->username, profile->genre, profile->mood,
            profile->language, profile->artist);
    fclose(file);
}

static void create_or_update_profile(UserProfile *profile, int is_new_profile) {
    char artist_input[MAX_NAME];

    printf("\n========== USER PROFILE =========\n");
    if (is_new_profile) {
        read_line("Enter your name: ", profile->username, sizeof(profile->username));
        if (profile->username[0] == '\0') {
            snprintf(profile->username, sizeof(profile->username), "Music Lover");
        }
    }

    choose_preference("Choose your favourite genre:", genres,
                      (int)(sizeof(genres) / sizeof(genres[0])),
                      profile->genre, sizeof(profile->genre));
    choose_preference("Choose your preferred mood:", moods,
                      (int)(sizeof(moods) / sizeof(moods[0])),
                      profile->mood, sizeof(profile->mood));
    choose_preference("Choose your preferred language:", languages,
                      (int)(sizeof(languages) / sizeof(languages[0])),
                      profile->language, sizeof(profile->language));

    read_line("Enter a favourite artist (or type Any): ", artist_input, sizeof(artist_input));
    if (artist_input[0] == '\0') {
        snprintf(profile->artist, sizeof(profile->artist), "Any");
    } else {
        snprintf(profile->artist, sizeof(profile->artist), "%s", artist_input);
    }

    save_profile(profile);
    printf("\nYour music preferences have been saved.\n");
}

static void display_profile(const UserProfile *profile) {
    printf("\n========== YOUR PROFILE =========\n");
    printf("Name              : %s\n", profile->username);
    printf("Favourite genre   : %s\n", profile->genre);
    printf("Preferred mood    : %s\n", profile->mood);
    printf("Preferred language: %s\n", profile->language);
    printf("Favourite artist  : %s\n", profile->artist);
}

static void load_feedback(void) {
    FILE *file = fopen(FEEDBACK_FILE, "r");
    int id;
    int likes;
    int dislikes;
    Song *song;

    if (file == NULL) {
        return;
    }

    while (fscanf(file, "%d %d %d", &id, &likes, &dislikes) == 3) {
        song = find_song(id);
        if (song != NULL && likes >= 0 && dislikes >= 0) {
            song->likes = likes;
            song->dislikes = dislikes;
        }
    }
    fclose(file);
}

static void save_feedback(void) {
    FILE *file = fopen(FEEDBACK_FILE, "w");
    int i;

    if (file == NULL) {
        printf("Warning: Could not save feedback.\n");
        return;
    }

    for (i = 0; i < SONG_COUNT; i++) {
        fprintf(file, "%d %d %d\n", songs[i].id, songs[i].likes, songs[i].dislikes);
    }
    fclose(file);
}

static int load_playlist(int playlist[], int maximum_size) {
    FILE *file = fopen(PLAYLIST_FILE, "r");
    int id;
    int count = 0;

    if (file == NULL) {
        return 0;
    }

    while (fscanf(file, "%d", &id) == 1 && count < maximum_size) {
        if (find_song(id) != NULL && !playlist_contains(playlist, count, id)) {
            playlist[count++] = id;
        }
    }
    fclose(file);
    return count;
}

static void save_playlist(const int playlist[], int playlist_count) {
    FILE *file = fopen(PLAYLIST_FILE, "w");
    int i;

    if (file == NULL) {
        printf("Warning: Could not save the playlist.\n");
        return;
    }

    for (i = 0; i < playlist_count; i++) {
        fprintf(file, "%d\n", playlist[i]);
    }
    fclose(file);
}

static void print_song(const Song *song) {
    printf("%-3d | %-24s | %-22s | %-10s | %-10s | %s\n",
           song->id, song->title, song->artist, song->genre,
           song->mood, song->language);
}

static void browse_songs(void) {
    int i;

    printf("\n========================== SONG LIBRARY ==========================\n");
    printf("ID  | Song                     | Artist                 | Genre      | Mood       | Language\n");
    printf("-------------------------------------------------------------------\n");
    for (i = 0; i < SONG_COUNT; i++) {
        print_song(&songs[i]);
    }
}

static int calculate_recommendation_score(const Song *song, const UserProfile *profile) {
    int score = 0;
    int feedback_adjustment;

    if (equals_ignore_case(profile->genre, "Any") ||
        equals_ignore_case(song->genre, profile->genre)) {
        score += 40;
    }

    if (equals_ignore_case(profile->mood, "Any") ||
        equals_ignore_case(song->mood, profile->mood)) {
        score += 30;
    }

    if (equals_ignore_case(profile->language, "Any") ||
        equals_ignore_case(song->language, profile->language)) {
        score += 20;
    }

    if (equals_ignore_case(profile->artist, "Any") || profile->artist[0] == '\0' ||
        equals_ignore_case(song->artist, profile->artist)) {
        score += 10;
    }

    feedback_adjustment = (song->likes * 3) - (song->dislikes * 5);
    if (feedback_adjustment > 20) {
        feedback_adjustment = 20;
    } else if (feedback_adjustment < -20) {
        feedback_adjustment = -20;
    }

    return score + feedback_adjustment;
}

static void recommend_songs(const UserProfile *profile) {
    int order[SONG_COUNT];
    int scores[SONG_COUNT];
    int i;
    int j;
    int temporary;
    int display_count = SONG_COUNT < 5 ? SONG_COUNT : 5;

    for (i = 0; i < SONG_COUNT; i++) {
        order[i] = i;
        scores[i] = calculate_recommendation_score(&songs[i], profile);
    }

    /* Sort song indexes from highest to lowest recommendation score. */
    for (i = 0; i < SONG_COUNT - 1; i++) {
        for (j = 0; j < SONG_COUNT - i - 1; j++) {
            if (scores[order[j]] < scores[order[j + 1]]) {
                temporary = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temporary;
            }
        }
    }

    printf("\n========== RECOMMENDED FOR %s =========\n", profile->username);
    printf("Based on your genre, mood, language and artist preferences.\n\n");
    for (i = 0; i < display_count; i++) {
        int index = order[i];
        printf("%d. %s - %s\n", i + 1, songs[index].title, songs[index].artist);
        printf("   Genre: %s | Mood: %s | Language: %s\n",
               songs[index].genre, songs[index].mood, songs[index].language);
        printf("   Recommendation score: %d | Likes: %d | Dislikes: %d\n\n",
               scores[index], songs[index].likes, songs[index].dislikes);
    }
    printf("Tip: Give Like/Dislike feedback to influence future recommendations.\n");
}

static void add_to_playlist(int playlist[], int *playlist_count) {
    int id;
    Song *song;

    id = read_integer("Enter the song ID to add: ");
    song = find_song(id);

    if (song == NULL) {
        printf("Song ID not found. Please check the song library.\n");
        return;
    }

    if (playlist_contains(playlist, *playlist_count, id)) {
        printf("This song is already in your playlist.\n");
        return;
    }

    if (*playlist_count >= MAX_PLAYLIST) {
        printf("Your playlist is full.\n");
        return;
    }

    playlist[*playlist_count] = id;
    (*playlist_count)++;
    save_playlist(playlist, *playlist_count);
    printf("Added '%s' to your playlist.\n", song->title);
}

static void view_playlist(const int playlist[], int playlist_count) {
    int i;
    Song *song;

    printf("\n========== YOUR PLAYLIST =========\n");
    if (playlist_count == 0) {
        printf("Your playlist is empty. Add songs from the song library.\n");
        return;
    }

    for (i = 0; i < playlist_count; i++) {
        song = find_song(playlist[i]);
        if (song != NULL) {
            printf("%d. %s - %s\n", i + 1, song->title, song->artist);
        }
    }
}

static void give_feedback(void) {
    int id;
    int choice;
    Song *song;

    id = read_integer("Enter the song ID for feedback: ");
    song = find_song(id);

    if (song == NULL) {
        printf("Song ID not found.\n");
        return;
    }

    printf("1. Like\n2. Dislike\n");
    choice = read_integer_in_range("Choose your feedback: ", 1, 2);

    if (choice == 1) {
        song->likes++;
        printf("You liked '%s'.\n", song->title);
    } else {
        song->dislikes++;
        printf("You disliked '%s'.\n", song->title);
    }

    save_feedback();
}

static void display_menu(void) {
    printf("\n\n========================================\n");
    printf("       MUSICMATE - MAIN MENU\n");
    printf("========================================\n");
    printf("1. View user profile\n");
    printf("2. Update music preferences\n");
    printf("3. Get song recommendations\n");
    printf("4. Browse all songs\n");
    printf("5. Add a song to playlist\n");
    printf("6. View my playlist\n");
    printf("7. Give song feedback (Like/Dislike)\n");
    printf("8. Exit\n");
    printf("========================================\n");
}

int main(void) {
    UserProfile profile;
    int playlist[MAX_PLAYLIST];
    int playlist_count;
    int choice;

    memset(&profile, 0, sizeof(profile));
    load_feedback();
    playlist_count = load_playlist(playlist, MAX_PLAYLIST);

    printf("========================================\n");
    printf("  Welcome to MusicMate!\n");
    printf("  Your Personal Music Recommendation System\n");
    printf("========================================\n");

    if (load_profile(&profile)) {
        printf("Welcome back, %s!\n", profile.username);
    } else {
        printf("Let's create your music profile first.\n");
        create_or_update_profile(&profile, 1);
    }

    while (1) {
        display_menu();
        choice = read_integer_in_range("Enter your choice (1-8): ", 1, 8);

        switch (choice) {
            case 1:
                display_profile(&profile);
                break;
            case 2:
                create_or_update_profile(&profile, 0);
                break;
            case 3:
                recommend_songs(&profile);
                break;
            case 4:
                browse_songs();
                break;
            case 5:
                add_to_playlist(playlist, &playlist_count);
                break;
            case 6:
                view_playlist(playlist, playlist_count);
                break;
            case 7:
                give_feedback();
                break;
            case 8:
                save_profile(&profile);
                save_playlist(playlist, playlist_count);
                save_feedback();
                printf("\nThank you for using MusicMate, %s!\n", profile.username);
                printf("Your profile, playlist and feedback have been saved.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
