#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_NAME 60
#define MAX_TEXT 40
#define MAX_PLAYLIST 100
#define MAX_HISTORY 100
#define PROFILE_FILE "user_profile.txt"
#define PLAYLIST_FILE "playlist.txt"
#define FEEDBACK_FILE "feedback.txt"
#define HISTORY_FILE "history.txt"

/* MusicMate Version 2.0 - standard C99, no external libraries required. */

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

typedef struct {
    int song_id;
    char timestamp[32];
} HistoryEntry;

static Song songs[] = {
    {1,  "Shake It Off",              "Taylor Swift",              "Pop",         "Happy",       "English",      0, 0},
    {2,  "Levitating",                "Dua Lipa",                  "Pop",         "Happy",       "English",      0, 0},
    {3,  "Someone Like You",          "Adele",                     "Pop",         "Sad",         "English",      0, 0},
    {4,  "Perfect",                   "Ed Sheeran",                "Pop",         "Romantic",    "English",      0, 0},
    {5,  "Believer",                  "Imagine Dragons",           "Rock",        "Energetic",   "English",      0, 0},
    {6,  "Counting Stars",            "OneRepublic",               "Pop",         "Energetic",   "English",      0, 0},
    {7,  "Hanya Rindu",               "Andmesh",                   "Pop",         "Sad",         "Indonesian",   0, 0},
    {8,  "Satu Bulan",                "Bernadya",                  "Pop",         "Sad",         "Indonesian",   0, 0},
    {9,  "Dynamite",                  "BTS",                       "K-Pop",       "Happy",       "Korean",       0, 0},
    {10, "Ditto",                     "NewJeans",                  "K-Pop",       "Relaxed",     "Korean",       0, 0},
    {11, "Love Scenario",             "iKON",                      "K-Pop",       "Happy",       "Korean",       0, 0},
    {12, "Kau Ilhamku",               "Man Bai",                   "Pop",         "Romantic",    "Malay",        0, 0},
    {13, "Patah Seribu",              "Shila Amzah",               "Pop",         "Sad",         "Malay",        0, 0},
    {14, "Gemuruh",                   "Faizal Tahir",              "Pop",         "Motivated",   "Malay",        0, 0},
    {15, "Blue Bossa",                "Kenny Dorham",              "Jazz",        "Relaxed",     "Instrumental", 0, 0},
    {16, "Clair de Lune",             "Claude Debussy",            "Classical",   "Focus",       "Instrumental", 0, 0},
    {17, "Lose Yourself",             "Eminem",                    "Hip-Hop",     "Motivated",   "English",      0, 0},
    {18, "Best Part",                 "Daniel Caesar ft. H.E.R.",  "R&B",         "Romantic",    "English",      0, 0},
    {19, "Just the Way You Are",      "Bruno Mars",                "Pop",         "Happy",       "English",      0, 0},
    {20, "Numb",                      "Linkin Park",               "Rock",        "Sad",         "English",      0, 0},
    {21, "Flowers",                   "Miley Cyrus",               "Pop",         "Motivated",   "English",      0, 0},
    {22, "As It Was",                 "Harry Styles",              "Pop",         "Reflective",  "English",      0, 0},
    {23, "Blinding Lights",           "The Weeknd",                "Pop",         "Energetic",   "English",      0, 0},
    {24, "Someone You Loved",         "Lewis Capaldi",             "Pop",         "Sad",         "English",      0, 0},
    {25, "Yellow",                    "Coldplay",                  "Alternative", "Relaxed",     "English",      0, 0},
    {26, "Viva La Vida",              "Coldplay",                  "Alternative", "Motivated",   "English",      0, 0},
    {27, "Until I Found You",         "Stephen Sanchez",           "Pop",         "Romantic",    "English",      0, 0},
    {28, "A Thousand Years",          "Christina Perri",           "Pop",         "Romantic",    "English",      0, 0},
    {29, "Hype Boy",                  "NewJeans",                  "K-Pop",       "Energetic",   "Korean",       0, 0},
    {30, "Spring Day",                "BTS",                       "K-Pop",       "Sad",         "Korean",       0, 0},
    {31, "Kill This Love",            "BLACKPINK",                 "K-Pop",       "Energetic",   "Korean",       0, 0},
    {32, "Golden Hour",               "JVKE",                      "Pop",         "Romantic",    "English",      0, 0},
    {33, "Sial",                      "Mahalini",                  "Pop",         "Sad",         "Indonesian",   0, 0},
    {34, "Tak Segampang Itu",         "Anggi Marito",              "Pop",         "Sad",         "Indonesian",   0, 0},
    {35, "Cinta Luar Biasa",          "Andmesh",                   "Pop",         "Romantic",    "Indonesian",   0, 0},
    {36, "Sempurna",                  "Andra and The Backbone",    "Rock",        "Romantic",    "Indonesian",   0, 0},
    {37, "Terukir Di Bintang",        "Yuna",                      "Pop",         "Romantic",    "Malay",        0, 0},
    {38, "Sampai Jadi Debu",          "Banda Neira",               "Indie",       "Reflective",  "Indonesian",   0, 0},
    {39, "Rasa Sayange",              "Traditional",               "Folk",        "Happy",       "Malay",        0, 0},
    {40, "River Flows in You",        "Yiruma",                    "Classical",   "Focus",       "Instrumental", 0, 0}
};

#define SONG_COUNT ((int)(sizeof(songs) / sizeof(songs[0])))

static const char *genres[] = {
    "Any", "Pop", "Rock", "R&B", "Hip-Hop", "Jazz", "Classical",
    "K-Pop", "Alternative", "Indie", "Folk"
};
static const char *moods[] = {
    "Any", "Happy", "Sad", "Relaxed", "Energetic", "Focus",
    "Romantic", "Motivated", "Reflective"
};
static const char *languages[] = {
    "Any", "English", "Malay", "Indonesian", "Korean", "Instrumental"
};

static int input_closed = 0;

static void strip_newline(char *text) {
    size_t length = strlen(text);
    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        text[length - 1] = '\0';
        length--;
    }
}

static void trim_spaces(char *text) {
    size_t start = 0;
    size_t end = strlen(text);
    while (text[start] != '\0' && isspace((unsigned char)text[start])) start++;
    while (end > start && isspace((unsigned char)text[end - 1])) end--;
    if (start > 0) memmove(text, text + start, end - start);
    text[end - start] = '\0';
}

static int read_line(const char *prompt, char *buffer, size_t size) {
    size_t length;
    int ch;
    if (prompt != NULL) printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        input_closed = 1;
        return 0;
    }
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else if (!feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    strip_newline(buffer);
    trim_spaces(buffer);
    return 1;
}

static int read_integer(const char *prompt) {
    char buffer[100];
    char *end;
    long value;
    if (!read_line(prompt, buffer, sizeof(buffer))) return -1;
    value = strtol(buffer, &end, 10);
    if (buffer[0] == '\0' || end == buffer) return -1;
    while (*end != '\0' && isspace((unsigned char)*end)) end++;
    if (*end != '\0' || value < -2147483647L || value > 2147483647L) return -1;
    return (int)value;
}

static int read_integer_in_range(const char *prompt, int minimum, int maximum) {
    int value;
    while (!input_closed) {
        value = read_integer(prompt);
        if (input_closed) return minimum;
        if (value >= minimum && value <= maximum) return value;
        printf("Please enter a number from %d to %d.\n", minimum, maximum);
    }
    return minimum;
}

static int equals_ignore_case(const char *first, const char *second) {
    while (*first != '\0' && *second != '\0') {
        if (tolower((unsigned char)*first) != tolower((unsigned char)*second)) return 0;
        first++;
        second++;
    }
    return *first == '\0' && *second == '\0';
}

static int contains_ignore_case(const char *text, const char *query) {
    size_t i, j;
    if (query[0] == '\0') return 1;
    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; query[j] != '\0'; j++) {
            if (text[i + j] == '\0' ||
                tolower((unsigned char)text[i + j]) != tolower((unsigned char)query[j])) break;
        }
        if (query[j] == '\0') return 1;
    }
    return 0;
}

static void choose_preference(const char *heading, const char *options[], int count,
                              char *destination, size_t destination_size) {
    int i, choice;
    printf("\n%s\n", heading);
    for (i = 0; i < count; i++) printf("%d. %s\n", i + 1, options[i]);
    choice = read_integer_in_range("Choose an option: ", 1, count);
    snprintf(destination, destination_size, "%s", options[choice - 1]);
}

static Song *find_song(int id) {
    int i;
    for (i = 0; i < SONG_COUNT; i++) if (songs[i].id == id) return &songs[i];
    return NULL;
}

static int playlist_contains(const int playlist[], int count, int song_id) {
    int i;
    for (i = 0; i < count; i++) if (playlist[i] == song_id) return 1;
    return 0;
}

static int count_song_listens(const HistoryEntry history[], int count, int song_id) {
    int i, total = 0;
    for (i = 0; i < count; i++) if (history[i].song_id == song_id) total++;
    return total;
}

static int load_profile(UserProfile *profile) {
    FILE *file = fopen(PROFILE_FILE, "r");
    if (file == NULL) return 0;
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
    fprintf(file, "%s\n%s\n%s\n%s\n%s\n", profile->username, profile->genre,
            profile->mood, profile->language, profile->artist);
    fclose(file);
}

static void update_preferences(UserProfile *profile) {
    choose_preference("Choose your favourite genre:", genres,
                      (int)(sizeof(genres) / sizeof(genres[0])), profile->genre, sizeof(profile->genre));
    choose_preference("Choose your preferred mood:", moods,
                      (int)(sizeof(moods) / sizeof(moods[0])), profile->mood, sizeof(profile->mood));
    choose_preference("Choose your preferred language:", languages,
                      (int)(sizeof(languages) / sizeof(languages[0])), profile->language, sizeof(profile->language));
    read_line("Favourite artist (or Any): ", profile->artist, sizeof(profile->artist));
    if (profile->artist[0] == '\0') snprintf(profile->artist, sizeof(profile->artist), "Any");
    save_profile(profile);
    printf("Music preferences updated successfully.\n");
}

static void create_profile(UserProfile *profile) {
    printf("\n========== CREATE MUSIC PROFILE ==========\n");
    read_line("Enter your name: ", profile->username, sizeof(profile->username));
    if (profile->username[0] == '\0') snprintf(profile->username, sizeof(profile->username), "Music Lover");
    snprintf(profile->artist, sizeof(profile->artist), "Any");
    update_preferences(profile);
}

static void display_profile(const UserProfile *profile) {
    printf("\n========== YOUR MUSIC PROFILE ==========\n");
    printf("Username          : %s\n", profile->username);
    printf("Favourite genre   : %s\n", profile->genre);
    printf("Preferred mood    : %s\n", profile->mood);
    printf("Preferred language: %s\n", profile->language);
    printf("Favourite artist  : %s\n", profile->artist);
}

static void manage_profile(UserProfile *profile) {
    int choice;
    char new_name[MAX_NAME];
    printf("\n========== PROFILE MANAGEMENT ==========\n");
    printf("1. Change username\n2. Update music preferences\n3. Update both\n4. Return to main menu\n");
    choice = read_integer_in_range("Choose an option: ", 1, 4);
    if (input_closed || choice == 4) return;
    if (choice == 1 || choice == 3) {
        read_line("Enter new username: ", new_name, sizeof(new_name));
        if (new_name[0] != '\0') snprintf(profile->username, sizeof(profile->username), "%s", new_name);
    }
    if (choice == 2 || choice == 3) update_preferences(profile);
    else save_profile(profile);
    printf("Profile saved.\n");
}

static void load_feedback(void) {
    FILE *file = fopen(FEEDBACK_FILE, "r");
    int id, likes, dislikes;
    Song *song;
    if (file == NULL) return;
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
    for (i = 0; i < SONG_COUNT; i++)
        fprintf(file, "%d %d %d\n", songs[i].id, songs[i].likes, songs[i].dislikes);
    fclose(file);
}

static int load_playlist(int playlist[], int maximum_size) {
    FILE *file = fopen(PLAYLIST_FILE, "r");
    int id, count = 0;
    if (file == NULL) return 0;
    while (fscanf(file, "%d", &id) == 1 && count < maximum_size) {
        if (find_song(id) != NULL && !playlist_contains(playlist, count, id)) playlist[count++] = id;
    }
    fclose(file);
    return count;
}

static void save_playlist(const int playlist[], int count) {
    FILE *file = fopen(PLAYLIST_FILE, "w");
    int i;
    if (file == NULL) {
        printf("Warning: Could not save the playlist.\n");
        return;
    }
    for (i = 0; i < count; i++) fprintf(file, "%d\n", playlist[i]);
    fclose(file);
}

static int load_history(HistoryEntry history[], int maximum_size) {
    FILE *file = fopen(HISTORY_FILE, "r");
    char line[128];
    char *separator;
    int id, count = 0;
    if (file == NULL) return 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        strip_newline(line);
        separator = strchr(line, '|');
        if (separator == NULL) continue;
        *separator = '\0';
        id = atoi(line);
        if (find_song(id) == NULL) continue;
        if (count == maximum_size) {
            memmove(history, history + 1, (size_t)(maximum_size - 1) * sizeof(history[0]));
            count--;
        }
        history[count].song_id = id;
        snprintf(history[count].timestamp, sizeof(history[count].timestamp), "%s", separator + 1);
        count++;
    }
    fclose(file);
    return count;
}

static void save_history(const HistoryEntry history[], int count) {
    FILE *file = fopen(HISTORY_FILE, "w");
    int i;
    if (file == NULL) {
        printf("Warning: Could not save listening history.\n");
        return;
    }
    for (i = 0; i < count; i++) fprintf(file, "%d|%s\n", history[i].song_id, history[i].timestamp);
    fclose(file);
}

static void record_listen(HistoryEntry history[], int *count) {
    int id;
    Song *song;
    time_t now;
    struct tm *time_info;
    char timestamp[32];
    id = read_integer("Enter the song ID you listened to: ");
    if (input_closed) return;
    song = find_song(id);
    if (song == NULL) {
        printf("Song ID not found. Browse the library and try again.\n");
        return;
    }
    now = time(NULL);
    time_info = localtime(&now);
    if (time_info != NULL) strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", time_info);
    else snprintf(timestamp, sizeof(timestamp), "Time unavailable");
    if (*count == MAX_HISTORY) {
        memmove(history, history + 1, (MAX_HISTORY - 1) * sizeof(history[0]));
        (*count)--;
    }
    history[*count].song_id = id;
    snprintf(history[*count].timestamp, sizeof(history[*count].timestamp), "%s", timestamp);
    (*count)++;
    save_history(history, *count);
    printf("Recorded '%s' by %s in your listening history.\n", song->title, song->artist);
}

static void print_song(const Song *song) {
    printf("%-3d | %-25s | %-25s | %-12s | %-12s | %s\n",
           song->id, song->title, song->artist, song->genre, song->mood, song->language);
}

static void browse_songs(void) {
    int i;
    printf("\n============================== MUSIC LIBRARY (%d SONGS) ==============================\n", SONG_COUNT);
    printf("ID  | Song                      | Artist                    | Genre        | Mood         | Language\n");
    printf("---------------------------------------------------------------------------------------\n");
    for (i = 0; i < SONG_COUNT; i++) print_song(&songs[i]);
}

static void search_songs(void) {
    int field, i, found = 0;
    char query[MAX_NAME];
    printf("\n========== SEARCH MUSIC LIBRARY ==========\n");
    printf("1. Song title\n2. Artist\n3. Genre\n4. Mood\n5. Language\n6. Search all fields\n");
    field = read_integer_in_range("Search by: ", 1, 6);
    if (input_closed) return;
    read_line("Enter search keyword: ", query, sizeof(query));
    if (query[0] == '\0') {
        printf("Search keyword cannot be empty.\n");
        return;
    }
    printf("\nSearch results for '%s':\n", query);
    printf("ID  | Song                      | Artist                    | Genre        | Mood         | Language\n");
    printf("---------------------------------------------------------------------------------------\n");
    for (i = 0; i < SONG_COUNT; i++) {
        int match = 0;
        if (field == 1 || field == 6) match = match || contains_ignore_case(songs[i].title, query);
        if (field == 2 || field == 6) match = match || contains_ignore_case(songs[i].artist, query);
        if (field == 3 || field == 6) match = match || contains_ignore_case(songs[i].genre, query);
        if (field == 4 || field == 6) match = match || contains_ignore_case(songs[i].mood, query);
        if (field == 5 || field == 6) match = match || contains_ignore_case(songs[i].language, query);
        if (match) {
            print_song(&songs[i]);
            found++;
        }
    }
    if (found == 0) printf("No matching songs found. Try another keyword.\n");
    else printf("\n%d matching song(s) found.\n", found);
}

static int calculate_recommendation_score(const Song *song, const UserProfile *profile,
                                          const HistoryEntry history[], int history_count) {
    int score = 0;
    int feedback_adjustment;
    if (equals_ignore_case(profile->genre, "Any") || equals_ignore_case(song->genre, profile->genre)) score += 35;
    if (equals_ignore_case(profile->mood, "Any") || equals_ignore_case(song->mood, profile->mood)) score += 25;
    if (equals_ignore_case(profile->language, "Any") || equals_ignore_case(song->language, profile->language)) score += 15;
    if (equals_ignore_case(profile->artist, "Any") || profile->artist[0] == '\0' ||
        equals_ignore_case(song->artist, profile->artist)) score += 25;

    feedback_adjustment = (song->likes * 3) - (song->dislikes * 4);
    if (feedback_adjustment > 20) feedback_adjustment = 20;
    if (feedback_adjustment < -20) feedback_adjustment = -20;
    score += feedback_adjustment;

    /* Small discovery bonus: suggest songs not yet marked as listened to. */
    if (count_song_listens(history, history_count, song->id) == 0) score += 5;
    return score;
}

static void recommend_songs(const UserProfile *profile, const HistoryEntry history[], int history_count) {
    int order[SONG_COUNT];
    int scores[SONG_COUNT];
    int i, j, temporary, display_count = SONG_COUNT < 5 ? SONG_COUNT : 5;
    for (i = 0; i < SONG_COUNT; i++) {
        order[i] = i;
        scores[i] = calculate_recommendation_score(&songs[i], profile, history, history_count);
    }
    /* Selection sort: highest recommendation score first. */
    for (i = 0; i < SONG_COUNT - 1; i++) {
        int best = i;
        for (j = i + 1; j < SONG_COUNT; j++) {
            if (scores[order[j]] > scores[order[best]]) best = j;
        }
        if (best != i) {
            temporary = order[i]; order[i] = order[best]; order[best] = temporary;
        }
    }
    printf("\n========== TOP %d MUSIC RECOMMENDATIONS ==========\n", display_count);
    printf("Preferences: %s genre | %s mood | %s language | %s artist\n\n",
           profile->genre, profile->mood, profile->language, profile->artist);
    for (i = 0; i < display_count; i++) {
        int index = order[i];
        int listens = count_song_listens(history, history_count, songs[index].id);
        printf("%d. %s - %s\n", i + 1, songs[index].title, songs[index].artist);
        printf("   %s | %s | %s | Score: %d | Listened: %d time(s)\n\n",
               songs[index].genre, songs[index].mood, songs[index].language, scores[index], listens);
    }
    printf("Scoring: Genre 35 + Mood 25 + Language 15 + Artist 25 (maximum base: 100).\n");
    printf("Feedback adjusts scores by up to +/-20; undiscovered songs receive +5.\n");
}

static void add_to_playlist(int playlist[], int *count) {
    int id;
    Song *song;
    id = read_integer("Enter the song ID to add: ");
    if (input_closed) return;
    song = find_song(id);
    if (song == NULL) {
        printf("Song ID not found. Browse the library and try again.\n");
        return;
    }
    if (playlist_contains(playlist, *count, id)) {
        printf("This song is already in your playlist.\n");
        return;
    }
    if (*count >= MAX_PLAYLIST) {
        printf("Your playlist is full.\n");
        return;
    }
    playlist[*count] = id;
    (*count)++;
    save_playlist(playlist, *count);
    printf("Added '%s' to your playlist.\n", song->title);
}

static void view_playlist(const int playlist[], int count) {
    int i;
    Song *song;
    printf("\n========== YOUR PLAYLIST (%d SONGS) ==========\n", count);
    if (count == 0) {
        printf("Your playlist is empty. Add songs from the music library.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        song = find_song(playlist[i]);
        if (song != NULL) printf("%d. [%d] %s - %s (%s)\n", i + 1, song->id, song->title, song->artist, song->genre);
    }
}

static void remove_from_playlist(int playlist[], int *count) {
    int id, i, found = -1;
    Song *song;
    if (*count == 0) {
        printf("Your playlist is empty.\n");
        return;
    }
    view_playlist(playlist, *count);
    id = read_integer("Enter the song ID to remove: ");
    if (input_closed) return;
    for (i = 0; i < *count; i++) if (playlist[i] == id) { found = i; break; }
    if (found < 0) {
        printf("That song ID is not in your playlist.\n");
        return;
    }
    song = find_song(id);
    for (i = found; i < *count - 1; i++) playlist[i] = playlist[i + 1];
    (*count)--;
    save_playlist(playlist, *count);
    printf("Removed '%s' from your playlist.\n", song != NULL ? song->title : "song");
}

static void give_feedback(void) {
    int id, choice;
    Song *song;
    id = read_integer("Enter the song ID for feedback: ");
    if (input_closed) return;
    song = find_song(id);
    if (song == NULL) {
        printf("Song ID not found.\n");
        return;
    }
    printf("1. Like\n2. Dislike\n");
    choice = read_integer_in_range("Choose your feedback: ", 1, 2);
    if (input_closed) return;
    if (choice == 1) {
        song->likes++;
        printf("You liked '%s'.\n", song->title);
    } else {
        song->dislikes++;
        printf("You disliked '%s'.\n", song->title);
    }
    save_feedback();
}

static void view_history(const HistoryEntry history[], int count) {
    int i, start;
    Song *song;
    printf("\n========== LISTENING HISTORY (%d RECORDS) ==========\n", count);
    if (count == 0) {
        printf("No listening history yet. Use option 10 to record a song you listened to.\n");
        return;
    }
    start = count > 20 ? count - 20 : 0;
    for (i = count - 1; i >= start; i--) {
        song = find_song(history[i].song_id);
        if (song != NULL)
            printf("%s | %s - %s\n", history[i].timestamp, song->title, song->artist);
    }
    if (count > 20) printf("Showing the 20 most recent records.\n");
}

static void show_statistics(int playlist_count,
                            const HistoryEntry history[], int history_count) {
    int i, j, total_likes = 0, total_dislikes = 0, unique_songs = 0;
    int top_count = 0;
    Song *top_song = NULL;
    const char *genre_names[SONG_COUNT];
    int genre_counts[SONG_COUNT];
    int genre_total = 0;

    for (i = 0; i < SONG_COUNT; i++) {
        total_likes += songs[i].likes;
        total_dislikes += songs[i].dislikes;
    }
    for (i = 0; i < SONG_COUNT; i++) {
        int listens = count_song_listens(history, history_count, songs[i].id);
        if (listens > 0) unique_songs++;
        if (listens > top_count) { top_count = listens; top_song = &songs[i]; }
        if (listens > 0) {
            for (j = 0; j < genre_total; j++)
                if (equals_ignore_case(genre_names[j], songs[i].genre)) break;
            if (j == genre_total) {
                genre_names[genre_total] = songs[i].genre;
                genre_counts[genre_total] = 0;
                genre_total++;
            }
            genre_counts[j] += listens;
        }
    }

    printf("\n========== MUSICMATE STATISTICS ==========\n");
    printf("Songs in library       : %d\n", SONG_COUNT);
    printf("Songs in your playlist : %d\n", playlist_count);
    printf("Listening records      : %d\n", history_count);
    printf("Unique songs listened  : %d\n", unique_songs);
    printf("Total likes            : %d\n", total_likes);
    printf("Total dislikes         : %d\n", total_dislikes);
    if (top_song != NULL)
        printf("Most listened song     : %s (%d time(s))\n", top_song->title, top_count);
    else
        printf("Most listened song     : No listening records yet\n");
    if (genre_total > 0) {
        printf("\nListening by genre:\n");
        for (i = 0; i < genre_total; i++) printf("- %-12s : %d\n", genre_names[i], genre_counts[i]);
    }
}

static void display_menu(void) {
    printf("\n====================================================\n");
    printf("             MUSICMATE - VERSION 2.0\n");
    printf("       Personalised Music Recommendation System\n");
    printf("====================================================\n");
    printf(" 1. View user profile\n");
    printf(" 2. Manage profile and preferences\n");
    printf(" 3. Get personalised recommendations\n");
    printf(" 4. Browse all songs\n");
    printf(" 5. Search songs by title, artist or category\n");
    printf(" 6. Add a song to playlist\n");
    printf(" 7. View playlist\n");
    printf(" 8. Remove a song from playlist\n");
    printf(" 9. Give song feedback (Like/Dislike)\n");
    printf("10. Record a song as listened\n");
    printf("11. View listening history\n");
    printf("12. View music statistics\n");
    printf("13. Exit and save data\n");
    printf("====================================================\n");
}

int main(void) {
    UserProfile profile;
    int playlist[MAX_PLAYLIST];
    HistoryEntry history[MAX_HISTORY];
    int playlist_count, history_count, choice;

    memset(&profile, 0, sizeof(profile));
    load_feedback();
    playlist_count = load_playlist(playlist, MAX_PLAYLIST);
    history_count = load_history(history, MAX_HISTORY);

    printf("====================================================\n");
    printf("             Welcome to MusicMate 2.0!\n");
    printf("       Your Personal Music Recommendation System\n");
    printf("====================================================\n");

    if (load_profile(&profile)) {
        printf("Welcome back, %s!\n", profile.username);
    } else {
        printf("Let's create your music profile first.\n");
        create_profile(&profile);
    }

    while (!input_closed) {
        display_menu();
        choice = read_integer_in_range("Enter your choice (1-13): ", 1, 13);
        if (input_closed) break;
        switch (choice) {
            case 1: display_profile(&profile); break;
            case 2: manage_profile(&profile); break;
            case 3: recommend_songs(&profile, history, history_count); break;
            case 4: browse_songs(); break;
            case 5: search_songs(); break;
            case 6: add_to_playlist(playlist, &playlist_count); break;
            case 7: view_playlist(playlist, playlist_count); break;
            case 8: remove_from_playlist(playlist, &playlist_count); break;
            case 9: give_feedback(); break;
            case 10: record_listen(history, &history_count); break;
            case 11: view_history(history, history_count); break;
            case 12: show_statistics(playlist_count, history, history_count); break;
            case 13:
                save_profile(&profile);
                save_playlist(playlist, playlist_count);
                save_feedback();
                save_history(history, history_count);
                printf("\nThank you for using MusicMate, %s!\n", profile.username);
                printf("Your profile, playlist, feedback and history have been saved.\n");
                return 0;
            default: printf("Invalid choice. Please try again.\n"); break;
        }
    }

    save_profile(&profile);
    save_playlist(playlist, playlist_count);
    save_feedback();
    save_history(history, history_count);
    printf("\nMusicMate closed. Your data has been saved.\n");
    return 0;
}
