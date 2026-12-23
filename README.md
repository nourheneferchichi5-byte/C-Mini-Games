# C-Mini-Games

Two console mini-games developed in C: **Hangman (Pendu)** and **Motus**, combined in a single program with a main menu.

This is my first university project, built in pairs during my first year of a Bachelor's degree in Business Computing at ISG, Tunisia. The in-game text is in French.

## Common Features

- Unique player nickname for each game
- Three difficulty levels: easy, medium and hard
- Time limit for each round (checked after each entry)
- One hint per round (type `?`), which costs 1 point if your score is above 0
- Score, replay option and a separate ranking for each game
- Words loaded from `mots.txt`

## Hangman (Pendu)

Guess the hidden word one letter at a time. A wrong letter costs one attempt. Letters already proposed are removed from the displayed alphabet.

| Level  | Attempts | Time | Word length |
|--------|----------|------|-------------|
| Easy   | 9        | 90 s | 3-6 letters |
| Medium | 7        | 70 s | 5-8 letters |
| Hard   | 5        | 50 s | 7+ letters  |

## Motus

Find the secret word by proposing words of the same length. The first letter is given.

- Well-placed letters appear in the word pattern
- Misplaced letters appear between brackets
- Absent letters are listed
- Invalid entries do not cost an attempt
- Guesses are not checked against a dictionary

| Level  | Attempts | Time  | Word length |
|--------|----------|-------|-------------|
| Easy   | 8        | 120 s | 4-5 letters |
| Medium | 6        | 90 s  | 6-7 letters |
| Hard   | 5        | 60 s  | 8+ letters  |

## Scoring

| Mistakes  | Points |
|-----------|--------|
| 0-1       | 4      |
| 2-3       | 3      |
| 4-5       | 2      |
| 6 or more | 1      |

Scores are kept only while the program is running.

## How to Run

**With Code::Blocks:** open `asd projet.cbp`, then press `F9` (Build and run).

**With GCC:**

```bash
gcc main.c -o mini-games
./mini-games
```

Keep `mots.txt` in the folder you run the program from.

## What I Practised

Arrays, strings, functions, loops, conditions, file reading, input validation, random selection and time handling.

## Authors

- Ferchichi Nourhene
- [Eya Habessi]
