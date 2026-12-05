MUSICMATE - PERSONALISED MUSIC PREFERENCE AND RECOMMENDATION SYSTEM

PROJECT TYPE
Console-based application written in standard C (C99).
No database or external C libraries are required.

FEATURES
1. Create and view a user profile.
2. Select preferred music genre, mood and language.
3. Enter a favourite artist.
4. Receive the five highest-scoring song recommendations.
5. Browse the built-in song library.
6. Add songs to a personal playlist.
7. Like or dislike songs to influence recommendation scores.
8. Save profile, playlist and feedback in text files.

FILES CREATED AUTOMATICALLY
- user_profile.txt: stores the user's profile and preferences.
- playlist.txt: stores song IDs in the user's playlist.
- feedback.txt: stores like and dislike counts for songs.

HOW TO COMPILE AND RUN (GCC)
1. Put music_preference_system.c in a folder.
2. Open Command Prompt or a terminal in that folder.
3. Compile with:
   gcc -std=c99 -Wall -Wextra music_preference_system.c -o MusicMate
4. Run on Windows:
   MusicMate.exe
   (Depending on your GCC setup, you may use: .\MusicMate.exe)
5. Run on macOS/Linux:
   ./MusicMate

USING CODE::BLOCKS OR DEV-C++
1. Create a new Console Application in C.
2. Add music_preference_system.c to the project.
3. Build and run the project.

IMPORTANT NOTES
- This version recommends and organises songs; it does not play MP3/audio files.
- The song library is built into the C source code. You can add more entries to the songs array.
- This version stores one local user profile at a time.
- Keep the generated text files in the same folder as the program so saved data can be loaded next time.

RECOMMENDATION SCORING
- Genre match: 40 points.
- Mood match: 30 points.
- Language match: 20 points.
- Favourite artist match: 10 points.
- Feedback adjustment: likes and dislikes can adjust the score by up to +20 or -20 points.
