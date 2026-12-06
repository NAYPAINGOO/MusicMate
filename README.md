# MusicMate 2.0 - Personalised Music Preference & Recommendation System

**MusicMate** is a console-based music preference and recommendation application developed entirely in standard C (C99). Users can maintain a local music profile, explore a built-in song library, receive ranked recommendations, manage a playlist, give song feedback, and record listening activity.

Version 2.0 expands the library to **40 songs** and adds search, playlist removal, listening history, statistics, and an improved recommendation score.

> MusicMate manages music information and recommendations. It does not stream or play audio files. Listening history is recorded when a user manually marks a song as listened to.

## Features

- **User profile:** create a local profile, change the username, and update genre, mood, language, and favourite-artist preferences.
- **40-song library:** browse songs across Pop, Rock, R&B, Hip-Hop, Jazz, Classical, K-Pop, Alternative, Indie, and Folk.
- **Personalised recommendations:** calculate and rank songs using weighted preference matching, feedback, and a small discovery bonus.
- **Search:** find songs by title, artist, genre, mood, language, or across all fields. Search is case-insensitive and supports partial matches.
- **Playlist management:** add songs, view the playlist, prevent duplicate entries, and remove songs by ID.
- **Like/dislike feedback:** save feedback counts and use them to adjust future recommendation scores.
- **Listening history:** manually record songs as listened to and review the most recent activity.
- **Music statistics:** view library and playlist sizes, listening totals, unique songs listened to, feedback totals, most-listened song, and listening activity by genre.
- **Local file storage:** preserve profile, playlist, feedback, and history between sessions without a database.

## Recommendation algorithm

Each song receives a base preference score out of 100:

| Preference match | Points |
|---|---:|
| Genre | 35 |
| Mood | 25 |
| Language | 15 |
| Favourite artist | 25 |
| **Maximum base score** | **100** |

If a preference is set to `Any`, the song receives the points for that category.

Feedback then adjusts the score:

```text
Feedback adjustment = (likes * 3) - (dislikes * 4)
```

The feedback adjustment is capped between **-20 and +20**. Songs that have not yet been marked as listened to receive a **+5 discovery bonus**.

```text
Final recommendation score = base preference score
                            + feedback adjustment
                            + discovery bonus
```

The program sorts the library by final score and displays the five highest-ranked songs. This is a transparent, rule-based algorithm; it does not use machine learning or claim to learn autonomously.

## Main menu

| Option | Function |
|---:|---|
| 1 | View user profile |
| 2 | Manage profile and preferences |
| 3 | Get personalised recommendations |
| 4 | Browse all songs |
| 5 | Search songs |
| 6 | Add a song to playlist |
| 7 | View playlist |
| 8 | Remove a song from playlist |
| 9 | Give song feedback (Like/Dislike) |
| 10 | Record a song as listened |
| 11 | View listening history |
| 12 | View music statistics |
| 13 | Exit and save data |

## Application interface previews

The images below are rendered captures of output produced by the MusicMate 2.0 C program during test runs. They show actual program text and results, but are not direct desktop screenshots from a user's Windows session.

### Main menu
![MusicMate main menu](screenshots/01-main-menu.png)

### User profile
![MusicMate user profile](screenshots/02-user-profile.png)

### Personalised recommendations
![MusicMate recommendations](screenshots/03-recommendations.png)

### Personal playlist
![MusicMate playlist](screenshots/04-playlist.png)

## C programming concepts

| Concept | How it is used |
|---|---|
| Variables and data types | Store preferences, song data, scores, and counters |
| Structures (`struct`) | Represent songs, user profiles, and history entries |
| Arrays | Store the music library, playlist, and recent history |
| Functions | Separate the application into reusable operations |
| Conditional statements | Validate input and match preferences |
| `switch` statement | Handle menu selections |
| Loops | Browse songs, search, calculate scores, and display results |
| String handling | Compare preferences and perform case-insensitive searches |
| File handling | Load and save profile, playlist, feedback, and history |
| Searching | Find songs by ID or text fields |
| Sorting | Rank recommendations by score |

## Project files and local data

```text
MusicMate/
|-- music_preference_system.c
|-- README.md
|-- README_MusicMate.txt
|-- CHANGELOG.md
|-- .gitignore
`-- screenshots/
    |-- 01-main-menu.png
    |-- 02-user-profile.png
    |-- 03-recommendations.png
    `-- 04-playlist.png
```

The application creates these local data files when needed:

| File | Contents |
|---|---|
| `user_profile.txt` | Username and music preferences |
| `playlist.txt` | Song IDs in the user's playlist |
| `feedback.txt` | Like and dislike totals for each song |
| `history.txt` | Manually recorded listening events and timestamps (up to the 100 most recent records) |

These data files are local and are excluded from Git by `.gitignore`. The program supports one local profile at a time. Feedback counts are stored per song on that computer, not separately for multiple accounts.

**Existing MusicMate data compatibility:** the original 20 song IDs and the profile, playlist, and feedback text-file formats are retained. The new history file is created when a song is first recorded in Version 2.0. Keep your existing data files in the same folder as the executable to continue using them.

## Requirements

- GCC compiler
- Windows, Linux, or macOS terminal
- No database or third-party C libraries required

## Compile and run

Clone the repository:

```bash
git clone https://github.com/NAYPAINGOO/MusicMate.git
cd MusicMate
```

Compile with GCC:

**Windows PowerShell**

```powershell
gcc -std=c99 -Wall -Wextra -pedantic music_preference_system.c -o MusicMate.exe
.\MusicMate.exe
```

**Linux / macOS**

```bash
gcc -std=c99 -Wall -Wextra -pedantic music_preference_system.c -o MusicMate
./MusicMate
```

## Build and test verification

The Version 2.0 source was compiled with GCC using `-std=c99 -Wall -Wextra -pedantic` without compiler warnings. A scripted smoke test exercised profile display, recommendations, case-insensitive search, playlist add/view/remove, like feedback, listening-history recording, statistics, and data saving.

## Current limitations

- The interface is command-line based.
- The application does not play MP3 files or connect to streaming services.
- The song library is predefined in the C source file.
- One local user profile is supported at a time.
- Listening history is based on manual user entries, not automatic playback detection.
- Feedback is stored per song on the local computer, not per individual account.

## Future improvements

- Add more songs and allow users to maintain a custom library.
- Support multiple local user profiles.
- Add playlist renaming and export.
- Add more advanced recommendation rules and evaluation tests.
- Consider audio playback through a suitable library in a future version.

## Learning outcomes

This project applies C programming fundamentals and intermediate concepts to a practical recommendation workflow. It demonstrates structured data, functions, arrays, string processing, searching, sorting, input validation, and persistent file handling.

**MusicMate 2.0 - Discover music that matches your preferences.**
