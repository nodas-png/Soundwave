## Soundwave – Πρόγραμμα Επεξεργασίας Ήχου

Το πρόγραμμα λειτουργεί αποκλειστικά με την πρότυπη είσοδο (stdin) / έξοδο (stdout) και επεξεργάζεται μόνο αρχεία ήχου WAV.

<br>

### Χρήση :

Το πρόγραμμα καλείται ως:

```bash
./soundwave subcommand [input] < input_audio.wav > output_audio.wav
```
> **π.χ.**&nbsp;&nbsp;`./soundwave rate 0.5 < input.wav > output.wav`
<br>

### Διαθέσιμες Υποεντολές :

- `info` – Έλεγχος και εμφάνιση πληροφοριών WAV
- `rate` – Μεταβολή ταχύτητας αναπαραγωγής
- `channel` – Επιλογή μόνο του αριστερού ή δεξιού καναλιού
- `volume` – Αλλαγή έντασης ήχου
- `generate` – Παραγωγή ήχου ( με βάση έναν μαθηματικό τύπο )

Κάθε υποεντολή υποστηρίζει και το όρισμα `--help` για επιπλέον βοήθεια και πληροφορίες

> **π.χ.**&nbsp;&nbsp;`./soundwave info --help`&nbsp;&nbsp;Ή&nbsp;&nbsp;`./soundwave --help`
<br>

### Μεταγλώττιση :

```bash
gcc -Ofast -Wall -Wextra -Werror -pedantic -o soundwave soundwave.c -lm
```
Απαιτείται το `math.h` για τη συνάρτηση `sin` και το `-lm` για σύνδεση με τη βιβλιοθήκη μαθηματικών.

<br>

### Αναλυτική περιγραφή υποεντολών :

#### 1. `Info` – Έλεγχος και πληροφορίες αρχείου WAV

- Διαβάζει ένα WAV file από την πρότυπη είσοδο (stdin).
- Ελέγχει αν τα δεδομένα του ακολουθούν σωστή δομή WAV.
- Εκτυπώνει:
```
size of file
size of format chunk (πρέπει να είναι 16)
WAVE type format (πρέπει να είναι 1)
mono/stereo (1 για mono, 2 για stereo)
sample rate
bytes/sec
block alignment
bits/sample
size of data chunk
```

Γίνονται και επιπλέον έλεγχοι:

- Έλεγχος αν λείπουν bytes ή είναι λιγότερα από όσα δηλώνει η κεφαλίδα.
- Έλεγχος αν το πραγματικό μέγεθος του αρχείου ξεπερνάει το αναμενόμενο  
  `Error! bad file size (found data past the expected end of file)`

**Χρήση:**

```bash
./soundwave info < input_audio.wav
```
<br>

#### 2. `Rate` – Μεταβολή ταχύτητας αναπαραγωγής

- Μεταβάλλει την ταχύτητα αναπαραγωγής χωρίς να αλλάζει τα δείγματα.
- Η κεφαλίδα ενημερώνεται, ενώ τα δεδομένα ήχου αντιγράφονται αυτούσια.

**Χρήση:**

```bash
./soundwave rate [fp_rate] < input_audio.wav > output_audio.wav
```
> **π.χ.**&nbsp;&nbsp;`./soundwave rate 0.5 < input.wav > output.wav`
<br>

#### 3. `Channel` – Επιλογή αριστερού ή δεξιού καναλιού

- Δέχεται ως παράμετρο `left` ή `right`.
  - Αν το αρχείο είναι μονοφωνικό, τα δεδομένα αντιγράφονται αυτούσια.
  - Αν είναι στερεοφωνικό αντιγράφει μόνο τα κατάλληλα bytes που αντιστοιχούν στο επιλεγμένο κανάλι.

**Χρήση:**

```bash
./soundwave channel [left/right] < input_audio.wav > output_audio.wav
```
> **π.χ.**&nbsp;&nbsp;`./soundwave channel left < input.wav > output.wav`&nbsp;&nbsp;Ή&nbsp;&nbsp;`./soundwave channel right < input.wav > output.wav`
<br>

#### 4. `Volume` – Ρύθμιση έντασης ήχου

- Γίνεται ενημέρωση όλων των δεδομένων ήχου βάσει του πολλαπλασιαστή `fp_multiplier` (ένταση του ήχου).
- Για 8-bit sample:
  - Περιορίζεται στα όρια `[0, 255]`
- Για 16-bit sample:
  - Περιορίζεται στα `[-32768, 32767]`
  - Γράφεται σε μορφή little endian στην έξοδο.

**Χρήση:**

```bash
./soundwave volume [fp_multiplier] < input_audio.wav > output_audio.wav
```
> **π.χ.**&nbsp;&nbsp;`./soundwave volume 2.0 < input.wav > output.wav`
<br>

#### 5. `Generate` – Παραγωγή ήχου με μαθηματική συνάρτηση

Παράγει μονοφωνικό 16-bit WAV με βάση τον μαθηματικό τύπο:

$f(t) = ⌊ amp * sin(2πf_c t - mi * sin(2πf_m t)) ⌋$

Όπου:

- `t` = Χρόνος
- `fm` = Frequency Modulation  
- `fc` = Carrier Frequency  
- `mi` = Modulation Index  
- `amp` = Amplitude  

Προεπιλεγμένες τιμές (αν δεν δοθούν παράμετροι):

- `--dur` = 3  
- `--sr` = 44100  
- `--fm` = 2.0  
- `--fc` = 1500.0  
- `--mi` = 100.0  
- `--amp` = 30000.0  

Τα δείγματα περιορίζονται στα όρια `[-32768, 32767]`.

**Χρήση:**

```bash
./soundwave generate [optional_input] > output_audio.wav
```
> **π.χ.**&nbsp;&nbsp;`./soundwave generate --dur 5 --fm 1.2 --fc 300 --mi 100 --amp 15000 > space.wav`
<br>

### Είσοδος / Έξοδος / Σφάλματα

- Είσοδος: πρότυπη είσοδος (`stdin`)  
- Έξοδος: πρότυπη έξοδος (`stdout`)  
- Μηνύματα Λάθους: πρότυπο σφάλμα (`stderr`)  
<br>

### Διαχείριση σφαλμάτων και κωδικοί εξόδου

- `0` - Επιτυχία  
- `1` - Σφάλμα, τυπώνεται μήνυμα στο `stderr` με περιγραφή όπως:  
  - `Error! "RIFF" not found`  
  - `Error! size of format chunk should be 16`  
  - `Error! WAVE type format should be 1`  
  - `Error! mono/stereo should be 1 or 2`  
  - `Error! bits/sample should be 8 or 16`  
  - `Error! insufficient data` κ.ά.  
<br>

### Βασικές Συναρτήσεις
- `Read2()` – Διαβάζει ακέραιο 2 bytes σε μορφή little endian  
- `Read4()` – Διαβάζει ακέραιο 4 bytes σε μορφή little endian  
- `Write2(int x)` – Γράφει ακέραιο 2 bytes ως little endian  
- `Write4(int x)` – Γράφει ακέραιο 4 bytes ως little endian  
- `ReadString(char str[])` – Έλεγχος αν τα επόμενα bytes ταιριάζουν με την επιθυμητή συμβολοσειρά  
- `WriteString(char str[])` – Γράφει συμβολοσειρά χαρακτήρα προς χαρακτήρα στα επόμενα bytes  

Αυτές οι συναρτήσεις επιτρέπουν πλήρη έλεγχο της δομής του αρχείου WAV, χωρίς χρήση εξωτερικών βιβλιοθηκών.
