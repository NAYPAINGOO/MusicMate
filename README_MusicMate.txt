MUSICMATE 2.0 - PERSONALISED MUSIC PREFERENCE AND RECOMMENDATION SYSTEM

PROJECT TYPE
Console-based application written in standard C (C99).
No database or third-party C libraries are required.

VERSION 2.0 FEATURES
1. Local user profile and preference editing.
2. Expanded built-in library of 40 songs.
3. Weighted recommendations based on genre, mood, language, and artist.
4. Like/dislike feedback that adjusts recommendation scores.
5. Case-insensitive search by title, artist, genre, mood, or language.
6. Add, view, and remove playlist songs.
7. Manually record songs as listened to.
8. View recent listening history.
9. View music statistics.
10. Save profile, playlist, feedback, and history in text files.

RECOMMENDATION SCORING
- Genre match: 35 points.
- Mood match: 25 points.
- Language match: 15 points.
- Favourite artist match: 25 points.
- Feedback adjustment: (likes * 3) - (dislikes * 4), capped from -20 to +20.
- Discovery bonus: +5 for songs not yet marked as listened to.
- The five highest-scoring songs are displayed.

HOW TO COMPILE AND RUN (GCC)
Windows PowerShell:
  gcc -std=c99 -Wall -Wextra -pedantic music_preference_system.c -o MusicMate.exe
  .\MusicMate.exe

Linux/macOS:
  gcc -std=c99 -Wall -Wextra -pedantic music_preference_system.c -o MusicMate
  ./MusicMate

LOCAL DATA FILES
- user_profile.txt: username and preferences.
- playlist.txt: saved song IDs.
- feedback.txt: like and dislike counts by song ID.
- history.txt: manually recorded listening events and timestamps.

IMPORTANT NOTES
- MusicMate organises songs and generates recommendations; it does not play audio.
- Listening history is recorded manually by selecting the relevant menu option.
- The application supports one local user profile at a time.
- Feedback is stored per song on the local computer, not per individual account.
- Keep the local data files in the same folder as the program to retain saved information.
- The original 20 song IDs and existing profile, playlist, and feedback formats are retained for Version 1 data compatibility.
