# 🎵 MusicMate – Personalised Music Preference & Recommendation System

**MusicMate** is a console-based music preference and recommendation system developed entirely using the C programming language.

The application allows users to create a music profile, select their preferred genres, moods, languages and artists, and receive personalised song recommendations based on their preferences.

Unlike a simple song-list application, MusicMate uses a **weighted scoring algorithm** to rank songs according to user preferences and feedback. Users can also create personal playlists and save their preferences for future sessions.

---

## 1. Project Overview

| Information | Details |
|---|---|
| Project Name | MusicMate |
| Project Type | Console-Based Application |
| Programming Language | C |
| C Standard | C99 |
| Compiler | GCC |
| Data Storage | Text File Handling |
| External Libraries | Not required |
| Database | Not required |

### Project Objectives

- Develop a music recommendation system using C programming.
- Allow users to customise their music preferences.
- Recommend songs based on multiple preference categories.
- Apply a weighted scoring algorithm to rank recommendations.
- Implement file handling to preserve user information.
- Demonstrate practical applications of fundamental and intermediate C programming concepts.

---

## 2. Key Features

### 2.1 User Profile Management
- Create a personal music profile.
- Enter a username.
- Select preferred music genres.
- Choose a preferred mood.
- Select a preferred language.
- Enter a favourite artist.
- View and update personal preferences.

### 2.2 Personalised Music Recommendations

The system analyses the user's preferences and calculates a recommendation score for each song.

It then ranks the songs from the highest score to the lowest score and displays the five highest-scoring recommendations.

### 2.3 Music Library

The application contains a built-in collection of 20 songs with information including:
- Song title
- Artist
- Genre
- Mood
- Language

### 2.4 Personal Playlist Management
- Add songs using their song IDs.
- View saved playlists.
- Prevent duplicate songs.
- Preserve playlist information between sessions.

### 2.5 Like and Dislike Feedback

Users can provide feedback on individual songs.

- Likes increase a song's recommendation score.
- Dislikes decrease a song's recommendation score.
- Feedback is saved and used in subsequent recommendation calculations.

### 2.6 Automatic Data Storage

The system uses file handling to save and retrieve information without requiring a database.

---

## 3. How the Recommendation Algorithm Works

MusicMate uses a **rule-based weighted scoring algorithm**.

Each song receives points according to how well it matches the user's selected preferences.

### Preference Scoring System

| Preference Category | Points |
|---|---:|
| Genre Match | 40 |
| Mood Match | 30 |
| Language Match | 20 |
| Favourite Artist Match | 10 |
| **Maximum Preference Score** | **100** |

Selecting "Any" for a preference category awards the corresponding points to every song in that category.

### Feedback Adjustment

The system also considers previous likes and dislikes.

**Formula:**

`Feedback Adjustment = (Likes × 3) − (Dislikes × 5)`

The feedback adjustment is limited to a minimum of -20 and a maximum of +20 points.

### Final Recommendation Score

`Final Score = Preference Score + Feedback Adjustment`

### Recommendation Process

1. Load the user's saved preferences.
2. Compare each song against the selected preferences.
3. Calculate the preference score.
4. Apply the like/dislike feedback adjustment.
5. Rank all songs from highest to lowest score.
6. Display the top five recommendations.

This approach makes recommendations more personalised while keeping the scoring process transparent and easy to understand.

**Note:** The recommendation system uses predefined rules and weighted scoring, not machine learning or artificial intelligence.

---

## 4. Application Workflow

The system follows this general process:

1. Launch the application.
2. Load an existing user profile or create a new profile.
3. Select music preferences.
4. Browse the available song library.
5. Generate personalised recommendations.
6. Add preferred songs to a playlist.
7. Provide like or dislike feedback.
8. Save information for future sessions.

---

## 5. Main Menu

The application provides eight main menu options:

| Option | Function |
|---|---|
| 1 | View User Profile |
| 2 | Update Music Preferences |
| 3 | Get Song Recommendations |
| 4 | Browse All Songs |
| 5 | Add a Song to Playlist |
| 6 | View My Playlist |
| 7 | Give Song Feedback (Like/Dislike) |
| 8 | Exit and Save Data |

---

## 6. C Programming Concepts Applied

This project demonstrates the practical use of several C programming concepts.

| C Concept | Application |
|---|---|
| Variables and Data Types | Store user preferences and song information |
| Structures (`struct`) | Organise user profiles and song records |
| Arrays | Store the song library and playlist |
| Functions | Divide the program into manageable modules |
| Conditional Statements | Check preference matches and user feedback |
| Switch Case | Control the main menu |
| Loops | Process songs and display recommendations |
| String Handling | Compare and manage user preferences |
| File Handling | Save and retrieve user data |
| Searching | Find songs using their IDs |
| Sorting | Rank songs according to recommendation scores |

### Important Functions

- `create_or_update_profile()` – Creates or updates user preferences.
- `calculate_recommendation_score()` – Calculates the score for each song.
- `recommend_songs()` – Ranks songs and displays recommendations.
- `browse_songs()` – Displays the complete music library.
- `add_to_playlist()` – Adds selected songs to the playlist.
- `give_feedback()` – Records likes and dislikes.
- `save_profile()` and `load_profile()` – Manage user profile storage.

---

## 7. Data Storage and File Handling

MusicMate automatically creates and manages three text files:

| File | Purpose |
|---|---|
| `user_profile.txt` | Stores username and music preferences |
| `playlist.txt` | Stores selected song IDs |
| `feedback.txt` | Stores song like and dislike counts |

These files allow the application to preserve information between sessions.

The application supports one local user profile at a time. Feedback counts are maintained per song rather than separately for different users.

---

## 8. Project Structure

```text
MusicMate/
│
├── music_preference_system.c
│
├── README.md
│
├── README_MusicMate.txt
│
└── .gitignore
```

The three data files are generated automatically when the application runs and are excluded from the Git repository.

---

## 9. Installation and Execution

### Requirements
- GCC Compiler
- Windows, Linux or macOS
- Terminal or Command Prompt

### Step 1: Clone the Repository

```bash
git clone https://github.com/NAYPAINGOO/MusicMate.git
```

### Step 2: Open the Project Folder

```bash
cd MusicMate
```

### Step 3: Compile the Program

**Windows:**

```bash
gcc -std=c99 -Wall -Wextra music_preference_system.c -o MusicMate.exe
```

**Linux/macOS:**

```bash
gcc -std=c99 -Wall -Wextra music_preference_system.c -o MusicMate
```

### Step 4: Run the Application

**Windows PowerShell:**

```powershell
.\MusicMate.exe
```

**Linux/macOS:**

```bash
./MusicMate
```

---

## 10. Current Project Limitations

- The application runs through a command-line interface.
- It manages music recommendations but does not play actual MP3 or audio files.
- The music library contains 20 predefined songs.
- The application supports one local user profile at a time.
- Music information is stored locally rather than retrieved from an online music platform.

---

## 11. Future Improvements

Potential enhancements include:

- Expand the music library with more songs and artists.
- Introduce multiple user accounts and individual profiles.
- Improve recommendation accuracy using more advanced algorithms.
- Add song searching and filtering.
- Introduce playlist editing and song removal.
- Develop a graphical user interface.
- Explore audio playback and online music integration through additional libraries or services.

---

## 12. Learning Outcomes

Through this project, I applied C programming concepts to develop a practical application involving user input, structured data management, recommendation logic, searching, sorting and file handling.

The project also provided an opportunity to understand how personalised recommendation systems can be implemented using a transparent, rule-based scoring approach.

---

**Developed as a C Programming Project.**

**MusicMate – Discover Music That Matches You. 🎧**
