#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Διαβάζει ακέραιο 2 bytes σε μορφή little endian
int Read2() {
    int byte1 = getchar();
    int byte2 = getchar();
    // Τα bytes διαβάζονται με τη σειρά που εμφανίζονται στο αρχείο ( χαμηλό - υψηλό )
    if(byte1 == EOF || byte2 == EOF) return -1; // Επιστρέφει -1 αν συναντηθεί EOF πριν διαβαστούν και τα δύο bytes
    return byte1 | (byte2 << 8);
}

// Διαβάζει ακέραιο 4 bytes σε μορφή little endian
int Read4() {
    int byte1 = getchar();
    int byte2 = getchar();
    int byte3 = getchar();
    int byte4 = getchar();
    // Κάθε επόμενο byte μετατοπίζεται 8 θέσεις πιο αριστερά και δημιουργείται ο 32-bit αριθμός
    if(byte1 == EOF || byte2 == EOF || byte3 == EOF || byte4 == EOF) return -1; // Επιστρέφει -1 αν συναντηθεί EOF πριν διαβαστούν και τα τέσσερα bytes
    return byte1 | (byte2 << 8) | (byte3 << 16) | (byte4 << 24);
}

// Έλεγχος αν τα επόμενα bytes ταιριάζουν με την επιθυμητή συμβολοσειρά
int ReadString(char str[]) {
    int size = strlen(str);

    for(int i = 0; i < size; i++) {
        int c = getchar();
        // Αν κάποιο από τα διαβασμένα bytes διαφέρει τότε η συμβολοσειρά δεν ταιριάζει
        if(c != str[i]) return 0; // Σε αυτή την περίπτωση επιστρέφει 0
    }
    return 1; // Επιστρέφει 1 αν ταιριάζει
}

// Γράφει ακέραιο 2 bytes ως little endian
void Write2(int x) {
    // Γράφεται πρώτα το λιγότερο σημαντικό byte και μετά το περισσότερο σημαντικό
    putchar(x & 0xFF);
    putchar((x >> 8) & 0xFF);
}

// Γράφει ακέραιο 4 bytes ως little endian
void Write4(int x) {
    // Χωρίζει τον 32-bit αριθμό σε 4 bytes και τα γράφει με σειρά little endian
    putchar(x & 0xFF);
    putchar((x >> 8) & 0xFF);
    putchar((x >> 16) & 0xFF);
    putchar((x >> 24) & 0xFF);
}

// Γράφει συμβολοσειρά χαρακτήρα προς χαρακτήρα στα επόμενα bytes
void WriteString(char str[]) {
    int size = strlen(str);

    for(int i = 0; i < size; i++) {
        putchar(str[i]);
    }
}

int Info() {
    // Έλεγχος αν ξεκινάει με τη συμβολοσειρά "RIFF"
    if(!ReadString("RIFF")) {
        fprintf(stderr, "Error! \"RIFF\" not found\n");
        return 1;
    }

    // Διαβάζεται το μέγεθος του αρχείου ( -8 bytes )
    int sizeOfFile = Read4();
    if(sizeOfFile == -1) return 1;
    printf("size of file: %u\n", sizeOfFile);

    // Έλεγχος αν τα επόμενα 4 bytes περιέχουν τους χαρακτήρες "WAVE"
    if(!ReadString("WAVE")) {
        fprintf(stderr, "Error! \"WAVE\" not found\n");
        return 1;
    }

    // Έλεγχος αν τα επόμενα 4 bytes περιέχουν τους χαρακτήρες "fmt "
    if(!ReadString("fmt ")) {
        fprintf(stderr, "Error! \"fmt \" not found\n");
        return 1;
    }

    // Διαβάζεται το μέγεθος του τμήματος format
    int formatSize = Read4();
    if(formatSize == -1) return 1;
    printf("size of format chunk: %u\n", formatSize);
    // Έλεγχος αν το τμήμα format έχει μέγεθος διάφορο του 16
    if(formatSize != 16) {
        fprintf(stderr, "Error! size of format chunk should be 16\n");
        return 1;
    }

    // Διαβάζεται ο τύπος του WAVE format
    int waveFormat = Read2();
    if(waveFormat == -1) return 1;
    printf("WAVE type format: %u\n", waveFormat);
    // Έλεγχος αν ο τύπος του WAVE format είναι διάφορος του 1
    if(waveFormat != 1) {
        fprintf(stderr, "Error! WAVE type format should be 1\n");
        return 1;
    }

    // Διαβάζεται αν ο ήχος ειναι μονοφωνικός ή στερεοφωνικός ( 1 ή 2 )
    int monoStereo = Read2();
    if(monoStereo == -1) return 1;
    printf("mono/stereo: %u\n", monoStereo);
    // Έλεγχος εγκυρότητας της τιμής του καναλιού
    if(monoStereo != 1 && monoStereo != 2) {
        fprintf(stderr, "Error! mono/stereo should be 1 or 2\n");
        return 1;
    }

    // Διαβάζεται ο ρυθμός δειγματοληψίας
    int sampleRate = Read4();
    if(sampleRate == -1) return 1;
    printf("sample rate: %u\n", sampleRate);

    // Διαβάζεται το πλήθος των bytes ανά δευτερόλεπτο ήχου
    int bytesPerSec = Read4();
    if(bytesPerSec == -1) return 1;
    printf("bytes/sec: %u\n", bytesPerSec);

    // Διαβάζεται το πλήθος των bytes ανά χρονική στιγμή ήχου
    int blockAlign = Read2();
    if(blockAlign == -1) return 1;
    printf("block alignment: %u\n", blockAlign);
    // Έλεγχος ότι ισχύει η ισότητα bytesPerSec = sampleRate * blockAlign
    if(bytesPerSec != sampleRate * blockAlign) {
        fprintf(stderr, "Error! bytes/second should be sample rate x block alignment\n");
        return 1;
    }

    // Διαβάζεται το πλήθος των bits ανά χρονική στιγμή ήχου για ένα μόνο κανάλι ( 8 ή 16 )
    int bitsPerSample = Read2();
    if(bitsPerSample == -1) return 1;
    printf("bits/sample: %u\n", bitsPerSample);
    // Έλεγχος εγκυρότητας της τιμής του bitsPerSample
    if(bitsPerSample != 8 && bitsPerSample != 16) {
        fprintf(stderr, "Error! bits/sample should be 8 or 16\n");
        return 1;
    }
    // Έλεγχος ότι ισχύει η ισότητα blockAlign = bitsPerSample/8 * monoStereo
    if(blockAlign != (bitsPerSample/8) * monoStereo) {
        fprintf(stderr, "Error! block alignment should be bits per sample / 8 x mono/stereo\n");
        return 1;
    }

    // Έλεγχος αν τα επόμενα 4 bytes περιέχουν τους χαρακτήρες "data" ( έναρξη data chunk )
    if(!ReadString("data")) {
        fprintf(stderr, "Error! \"data\" not found\n");
        return 1;
    }

    // Διαβάζεται ο χώρος που καταλαμβάνουν τα δεδομένα του τμήματος data
    int sizeOfData = Read4();
    if(sizeOfData == -1) return 1;
    printf("size of data chunk: %u\n", sizeOfData);

    // Μέτρηση ψηφιοποιημένων δεδομένων ήχου που ακολουθούν με χρονική σειρά
    int sum = 0;
    int c = getchar();
    while(c != EOF) {
        sum++;
        c = getchar();
    }

    // Έλεγχος αν λείπουν bytes ή είναι λιγότερα από όσα δηλώνει η κεφαλίδα
    if(sum < sizeOfData) {
        fprintf(stderr, "Error! insufficient data\n");
        return 1;
    }

    // Έλεγχος αν το πραγματικό μέγεθος του αρχείου ξεπερνάει το μέγεθος που είναι δηλωμένο ( sizeOfFile + 8 )
    int expectedSizeOfFile = sizeOfFile + 8;
    int actualSizeOfFile = 44 + sum;
    if(actualSizeOfFile > expectedSizeOfFile) {
        fprintf(stderr, "Error! bad file size (found data past the expected end of file)\n");
        return 1;
    }

    return 0;
}

int Rate(double rate) {
    // Αντιγράφεται η συμβολοσειρά "RIFF" στα επόμενα bytes αν υπάρχει
    if(!ReadString("RIFF")) {
        fprintf(stderr, "Error! \"RIFF\" not found\n");
        return 1;
    }
    WriteString("RIFF");

    // Διαβάζεται το μέγεθος του αρχείου και αντιγράφεται στα επόμενα bytes
    int sizeOfFile = Read4();
    if(sizeOfFile == -1) return 1;
    Write4(sizeOfFile);

    // Αντιγράφεται η συμβολοσειρά "WAVE" στα επόμενα bytes αν υπάρχει
    if(!ReadString("WAVE")) {
        fprintf(stderr, "Error! \"WAVE\" not found\n");
        return 1;
    }
    WriteString("WAVE");

    // Αντιγράφεται η συμβολοσειρά "fmt " στα επόμενα bytes αν υπάρχει
    if(!ReadString("fmt ")) {
        fprintf(stderr, "Error! \"fmt \" not found\n");
        return 1;
    }
    WriteString("fmt ");

    // Διαβάζονται όλες οι υπόλοιπες πληροφορίες και γίνεται έλεγχος εγκυρότητας
    int formatSize = Read4();
    if(formatSize == -1) return 1;
    // Έλεγχος αν το τμήμα format έχει μέγεθος διάφορο του 16
    if(formatSize != 16) {
        fprintf(stderr, "Error! size of format chunk should be 16\n");
        return 1;
    }

    int waveFormat = Read2();
    if(waveFormat == -1) return 1;
    // Έλεγχος αν ο τύπος του WAVE format είναι διάφορος του 1
    if(waveFormat != 1) {
        fprintf(stderr, "Error! WAVE type format should be 1\n");
        return 1;
    }

    int monoStereo = Read2();
    if(monoStereo == -1) return 1;
    // Έλεγχος εγκυρότητας της τιμής του καναλιού
    if(monoStereo != 1 && monoStereo != 2) {
        fprintf(stderr, "Error! mono/stereo should be 1 or 2\n");
        return 1;
    }

    int sampleRate = Read4();
    if(sampleRate == -1) return 1;

    int bytesPerSec = Read4();
    if(bytesPerSec == -1) return 1;

    int blockAlign = Read2();
    if(blockAlign == -1) return 1;

    int bitsPerSample = Read2();
    if(bitsPerSample == -1) return 1;
    // Έλεγχος εγκυρότητας της τιμής του bitsPerSample
    if(bitsPerSample != 8 && bitsPerSample != 16) {
        fprintf(stderr, "Error! bits/sample should be 8 or 16\n");
        return 1;
    }

    //Επιπλέον έλεγχοι ορθότητας του αρχείου
    if(bytesPerSec != sampleRate * blockAlign) {
        fprintf(stderr, "Error! bytes/second should be sample rate x block alignment\n");
        return 1;
    }
    if(blockAlign != (bitsPerSample/8) * monoStereo) {
        fprintf(stderr, "Error! block alignment should be bits per sample / 8 x mono/stereo\n");
        return 1;
    }

    // Υπολογισμός νέων SampleRate και BytesPerSec
    int newSampleRate = sampleRate * rate;
    int newBytesPerSec = bytesPerSec * rate;

    // Γράφονται στα επόμενα bytes οι ενημερωμένες τιμές
    Write4(formatSize);
    Write2(waveFormat);
    Write2(monoStereo);
    Write4(newSampleRate);
    Write4(newBytesPerSec);
    Write2(blockAlign);
    Write2(bitsPerSample);

    // Αντιγράφεται η συμβολοσειρά "data" στα επόμενα bytes αν υπάρχει
    if(!ReadString("data")) {
        fprintf(stderr, "Error! \"data\" not found\n");
        return 1;
    }
    WriteString("data");

    // Διαβάζεται ο χώρος που καταλαμβάνουν τα δεδομένα του τμήματος data και αντιγράφεται στα επόμενα bytes
    int sizeOfData = Read4();
    if(sizeOfData == -1) return 1;
    Write4(sizeOfData);

    // Γίνεται αυτούσια αντιγραφή όλων των δεδομένων ήχου που ακολουθούν με χρονική σειρά
    int c = getchar();
    while(c != EOF) {
        putchar(c);
        c = getchar();
    }

    return 0;
}

int Channel(char ch[]) {
    int channelChosen = strcmp(ch, "left"); // 0 αν επιλέχθηκε "left", διαφορετικό του 0 αν επιλέχθηκε "right"

    // Έλεγχος αν ξεκινάει με τη συμβολοσειρά "RIFF"
    if(!ReadString("RIFF")) {
        fprintf(stderr, "Error! \"RIFF\" not found\n");
        return 1;
    }

    // Διαβάζεται το μέγεθος του αρχείου και αντιγράφεται προσωρινά
    int sizeOfFile = Read4();
    if(sizeOfFile == -1) return 1;

    // Έλεγχος αν τα επόμενα 4 bytes περιέχουν τους χαρακτήρες "WAVE"
    if(!ReadString("WAVE")) {
        fprintf(stderr, "Error! \"WAVE\" not found\n");
        return 1;
    }

    // Έλεγχος αν τα επόμενα 4 bytes περιέχουν τους χαρακτήρες "fmt "
    if(!ReadString("fmt ")) {
        fprintf(stderr, "Error! \"fmt \" not found\n");
        return 1;
    }

    // Διαβάζονται όλες οι υπόλοιπες πληροφορίες και γίνεται έλεγχος εγκυρότητας
    int formatSize = Read4();
    if(formatSize == -1) return 1;
    // Έλεγχος αν το τμήμα format έχει μέγεθος διάφορο του 16
    if(formatSize != 16) {
        fprintf(stderr, "Error! size of format chunk should be 16\n");
        return 1;
    }

    int waveFormat = Read2();
    if(waveFormat == -1) return 1;
    // Έλεγχος αν ο τύπος του WAVE format είναι διάφορος του 1
    if(waveFormat != 1) {
        fprintf(stderr, "Error! WAVE type format should be 1\n");
        return 1;
    }

    int monoStereo = Read2();
    if(monoStereo == -1) return 1;
    // Έλεγχος εγκυρότητας της τιμής του καναλιού
    if(monoStereo != 1 && monoStereo != 2) {
        fprintf(stderr, "Error! mono/stereo should be 1 or 2\n");
        return 1;
    }

    int sampleRate = Read4();
    if(sampleRate == -1) return 1;

    int bytesPerSec = Read4();
    if(bytesPerSec == -1) return 1;

    int blockAlign = Read2();
    if(blockAlign == -1) return 1;

    int bitsPerSample = Read2();
    if(bitsPerSample == -1) return 1;
    // Έλεγχος εγκυρότητας της τιμής του bitsPerSample
    if(bitsPerSample != 8 && bitsPerSample != 16) {
        fprintf(stderr, "Error! bits/sample should be 8 or 16\n");
        return 1;
    }

    //Επιπλέον έλεγχοι ορθότητας του αρχείου
    if(bytesPerSec != sampleRate * blockAlign) {
        fprintf(stderr, "Error! bytes/second should be sample rate x block alignment\n");
        return 1;
    }
    if(blockAlign != (bitsPerSample/8) * monoStereo) {
        fprintf(stderr, "Error! block alignment should be bits per sample / 8 x mono/stereo\n");
        return 1;
    }

    // Έλεγχος αν τα επόμενα 4 bytes περιέχουν τους χαρακτήρες "data" ( έναρξη data chunk )
    if(!ReadString("data")) {
        fprintf(stderr, "Error! \"data\" not found\n");
        return 1;
    }

    // Διαβάζεται ο χώρος που καταλαμβάνουν τα δεδομένα του τμήματος data
    int sizeOfData = Read4();
    if(sizeOfData == -1) return 1;

    // Ενημερώνονται οι τιμές ανάλογα με το είδος του καναλιού
    int newSizeOfData = sizeOfData / monoStereo;
    int newSizeOfFile = sizeOfFile - (sizeOfData - newSizeOfData);
    int newMonoStereo = 1; // Ο ήχος γίνεται μονοφωνικός άρα έχει μόνο ένα κανάλι (αριστερό ή δεξί)
    int newBytesPerSec = (bitsPerSample / 8) * newMonoStereo * sampleRate;
    int newBlockAlign = (bitsPerSample / 8) * newMonoStereo;

    // Γράφονται στα επόμενα bytes οι ενημερωμένες τιμές
    WriteString("RIFF");
    Write4(newSizeOfFile);
    WriteString("WAVE");
    WriteString("fmt ");
    Write4(formatSize);
    Write2(waveFormat);
    Write2(newMonoStereo);
    Write4(sampleRate);
    Write4(newBytesPerSec);
    Write2(newBlockAlign);
    Write2(bitsPerSample);
    WriteString("data");
    Write4(newSizeOfData);

    // Διαβάζονται και αντιγράφονται τα δεδομένα
    if(monoStereo == 1) {
        // Αν ειναι μονοφωνικό τότε αντιγράφονται αυτούσια τα δεδομένα ήχου που ακολουθούν
        int c = getchar();
        while(c != EOF) {
            putchar(c);
            c = getchar();
        }
    }
    else if(monoStereo == 2) {
        // Αν ειναι στερεοφωνικό
        if(bitsPerSample == 8) {
            // 8-bit, άρα το κάθε sample αποτελείται από 1 byte
            for(int i = 0; i < sizeOfData; i += 2) {
                int left = getchar();
                int right = getchar();
                // Αντιγραφή μόνο του byte που ατνιστοιχεί στο κανάλι που επιλέχθηκε
                if(channelChosen == 0) {
                    putchar(left);
                }else {
                    putchar(right);
                }
            }
        }else {
            // 16-bit, άρα το κάθε sample αποτελείται από 2 bytes
            for(int i = 0; i < sizeOfData; i += 4) {
                int left1 = getchar();
                int left2 = getchar();
                int right1 = getchar();
                int right2 = getchar();
                // Αντιγραφή μόνο των bytes που ατνιστοιχούν στο κανάλι που επιλέχθηκε
                if(channelChosen == 0) {
                    putchar(left1);
                    putchar(left2);
                } else {
                    putchar(right1);
                    putchar(right2);
                }
            }
        }
    }

    return 0;
}

int Volume(double mul) {
    // Αντιγράφεται η συμβολοσειρά "RIFF" στα επόμενα bytes αν υπάρχει
    if(!ReadString("RIFF")) {
        fprintf(stderr, "Error! \"RIFF\" not found\n");
        return 1;
    }
    WriteString("RIFF");

    // Διαβάζεται το μέγεθος του αρχείου και αντιγράφεται στα επόμενα bytes
    int sizeOfFile = Read4();
    if(sizeOfFile == -1) return 1;
    Write4(sizeOfFile);

    // Αντιγράφεται η συμβολοσειρά "WAVE" στα επόμενα bytes αν υπάρχει
    if(!ReadString("WAVE")) {
        fprintf(stderr, "Error! \"WAVE\" not found\n");
        return 1;
    }
    WriteString("WAVE");

    // Αντιγράφεται η συμβολοσειρά "fmt " στα επόμενα bytes αν υπάρχει
    if(!ReadString("fmt ")) {
        fprintf(stderr, "Error! \"fmt \" not found\n");
        return 1;
    }
    WriteString("fmt ");

    // Διαβάζονται και αντιγράφονται όλες οι υπόλοιπες πληροφορίες και γίνεται έλεγχος εγκυρότητας
    int formatSize = Read4();
    if(formatSize == -1) return 1;
    // Έλεγχος αν το τμήμα format έχει μέγεθος διάφορο του 16
    if(formatSize != 16) {
        fprintf(stderr, "Error! size of format chunk should be 16\n");
        return 1;
    }
    Write4(formatSize);

    int waveFormat = Read2();
    if(waveFormat == -1) return 1;
    // Έλεγχος αν ο τύπος του WAVE format είναι διάφορος του 1
    if(waveFormat != 1) {
        fprintf(stderr, "Error! WAVE type format should be 1\n");
        return 1;
    }
    Write2(waveFormat);

    int monoStereo = Read2();
    if(monoStereo == -1) return 1;
    // Έλεγχος εγκυρότητας της τιμής του καναλιού
    if(monoStereo != 1 && monoStereo != 2) {
        fprintf(stderr, "Error! mono/stereo should be 1 or 2\n");
        return 1;
    }
    Write2(monoStereo);

    int sampleRate = Read4();
    if(sampleRate == -1) return 1;
    Write4(sampleRate);

    int bytesPerSec = Read4();
    if(bytesPerSec == -1) return 1;
    Write4(bytesPerSec);

    int blockAlign = Read2();
    if(blockAlign == -1) return 1;
    Write2(blockAlign);

    int bitsPerSample = Read2();
    if(bitsPerSample == -1) return 1;
    // Έλεγχος εγκυρότητας της τιμής του bitsPerSample
    if(bitsPerSample != 8 && bitsPerSample != 16) {
        fprintf(stderr, "Error! bits/sample should be 8 or 16\n");
        return 1;
    }
    Write2(bitsPerSample);
    
    //Επιπλέον έλεγχοι ορθότητας του αρχείου
    if(bytesPerSec != sampleRate * blockAlign) {
        fprintf(stderr, "Error! bytes/second should be sample rate x block alignment\n");
        return 1;
    }
    if(blockAlign != (bitsPerSample/8) * monoStereo) {
        fprintf(stderr, "Error! block alignment should be bits per sample / 8 x mono/stereo\n");
        return 1;
    }

    // Αντιγράφεται η συμβολοσειρά "data" στα επόμενα bytes αν υπάρχει
    if(!ReadString("data")) {
        fprintf(stderr, "Error! \"data\" not found\n");
        return 1;
    }
    WriteString("data");

    // Διαβάζεται ο χώρος που καταλαμβάνουν τα δεδομένα του τμήματος data και αντιγράφεται στα επόμενα bytes
    int sizeOfData = Read4();
    if(sizeOfData == -1) return 1;
    Write4(sizeOfData);

    // Γίνεται ενημέρωση όλων των δεδομένων ήχου που ακολουθούν βάσει την μεταβλητή mul ( ένταση του ήχου )
    if(bitsPerSample == 8) {
        int c = getchar();
        while(c != EOF) {
            double newC = c * mul;

            // Περιορίζεται η τιμή του newC, ώστε να μην ξεπερνάει τα όρια [0, 255]
            if(newC > 255) newC = 255;
            if(newC < 0) newC = 0;

            // Η τιμή στρογγυλοποιείται προς τα κάτω με cast σε int
            putchar((int)newC); // Γράφεται το νέο sample στα δεδομένα ήχου
            c = getchar();
        }
    }else {
        int c1 = getchar();
        int c2 = getchar();

        while(c1 != EOF && c2 != EOF) {
            int c = c1 | (c2 << 8);
            double newC = c * mul;

            // Περιορίζεται η τιμή του newC, ώστε να μην ξεπερνάει τα όρια [-32768, 32767]
            if(newC > 32767) newC = 32767;
            if(newC < -32768) newC = -32768;

            // Η τιμή στρογγυλοποιείται προς τα κάτω με cast σε int
            Write2((int)newC); // Γράφεται το νέο sample στα δεδομένα ήχου σε μορφή little endian
            c1 = getchar();
            c2 = getchar();
        }
    }

    return 0;
}

void mysound(int dur, int sr, double fm, double fc, double mi, double amp) {
    // Υπολογισμός & Αρχικοποίηση δεδομένων
    int sampleCount = dur * sr;

    int monoStereo = 1;
    int bitsPerSample = 16;
    int blockAlign = (bitsPerSample / 8) * monoStereo; // θα είναι πάντα 2
    int bytesPerSec = sr * blockAlign;

    int sizeOfData = sampleCount * blockAlign; // 2 bytes ανα δείγμα ήχου ( 16-bit )
    int sizeOfFile = 36 + sizeOfData; // Εξαιρούνται το RIFF και το μέγεθος του αρχείου
    
    // Γράφονται τα απαραίτητα στοιχεία του αρχείου WAV
    WriteString("RIFF");
    Write4(sizeOfFile);
    WriteString("WAVE");
    WriteString("fmt ");
    Write4(16);
    Write2(1);
    Write2(monoStereo);
    Write4(sr);
    Write4(bytesPerSec);
    Write2(blockAlign);
    Write2(bitsPerSample);
    WriteString("data");
    Write4(sizeOfData);

    // Δημιουργούνται τα δείγματα ήχου με βάση τον μαθηματικό τύπο
    for(int n = 0; n < sampleCount; n++) {
        double t = (double)n / sr; // (t) Χρόνος = αριθμός-δείγματος / δείγματα-ανά-δευτερόλεπτο
        int calcSample = (int)(amp * sin((2 * M_PI * fc * t) - (mi * sin(2 * M_PI * fm * t)))); // M_PI = π

        // Περιορίζεται η τιμή του calcSample, ώστε να μην ξεπερνάει τα όρια [-32768, 32767]
        if(calcSample > 32767) calcSample = 32767;
        if(calcSample < -32768) calcSample = -32768;

        // Γράφεται το δείγμα στα επόμενα bytes σε μορφή little endian
        Write2(calcSample);
    }
}

int main(int argc, char *argv[]) {
    if(argc < 2) return 1;

    // Αν ζητούνται τα στοιχεία του αρχείου wav και έλεγχος της ορθότητας τους
    if(strcmp(argv[1], "info") == 0) {
        if(argc == 3 && strcmp(argv[2], "--help") == 0){ // Εκτύπωση manual για διευκόλυνση του χρήστη ( --help )
            printf("Info Subcommand - Soundwave\n");
            printf("Author : Επαμεινώνδας Παναγιωτακόπουλος (sdi2500151)\n");
            printf("\nDescription:\n");
            printf("- Reads a WAV file from the standard input, checks whether its data follow\n");
            printf("a correct WAV format, and prints the relevant information about the audio file.\n");
            printf("\nInput:\n");
            printf("- A WAV file\n");
            printf("Given through standard input (stdin).\n");
            printf("\nOutput ( if WAV file is correctly formatted ):\n");
            printf("- size of file:\n");
            printf("- size of format chunk: ( should be 16 )\n");
            printf("- WAVE type format: ( should be 1 )\n");
            printf("- mono/stereo: ( 1 - mono, 2 - stereo )\n");
            printf("- sample rate:\n");
            printf("- bytes/sec:\n");
            printf("- block alignment:\n");
            printf("- bits/sample:\n");
            printf("- size of data chunk:\n");
            printf("\nUsage:\n");
            printf("./soundwave info < input_audio.wav\n");
            printf("\nExit Codes:\n");
            printf("0 - Success\n");
            printf("1 - Error, prints message to standard error (stderr)\n");
        }else {
            return Info();
        }
    }

    // Αν ζητείται μεταβολή της ταχύτητας αναπαραγωγής
    if(strcmp(argv[1], "rate") == 0) {
        if(argc == 3 && strcmp(argv[2], "--help") == 0){ // Εκτύπωση manual για διευκόλυνση του χρήστη ( --help )
            printf("Rate Subcommand - Soundwave\n");
            printf("Author : Επαμεινώνδας Παναγιωτακόπουλος (sdi2500151)\n");
            printf("\nDescription:\n");
            printf("- Modifies playback speed of the input WAV file\n");
            printf("and the sample data remain unchanged.\n");
            printf("\nInput:\n");
            printf("- A WAV file\n");
            printf("- A floating point number ( rate )\n");
            printf("Both given through standard input (stdin)\n");
            printf("\nOutput ( if WAV file is correctly formatted ):\n");
            printf("- A WAV file streamed to stdout with changes to:\n");
            printf("1. SampleRate\n");
            printf("2. BytesPerSec\n");
            printf("\nUsage:\n");
            printf("./soundwave rate [fp_rate] < input_audio.wav > output_audio.wav\n");
            printf("\nExit Codes:\n");
            printf("0 - Success\n");
            printf("1 - Error, prints message to standard error (stderr)\n");
        }else {
            if(argc != 3) return 1;
            double fpRate = atof(argv[2]); // Μετατροπή string σε δεκαδικό ( double )
            return Rate(fpRate);
        }
    }

    // Αν ζητείται επιλογή καναλιού ( left / right )
    if(strcmp(argv[1], "channel") == 0) {
        if(argc == 3 && strcmp(argv[2], "--help") == 0){ // Εκτύπωση manual για διευκόλυνση του χρήστη ( --help )
            printf("Channel Subcommand - Soundwave\n");
            printf("Author : Επαμεινώνδας Παναγιωτακόπουλος (sdi2500151)\n");
            printf("\nDescription:\n");
            printf("- Selects one channel from a stereo WAV file\n");
            printf("and outputs only the left or right audio data.\n");
            printf("- Mono files will remain unchanged.\n");
            printf("\nInput:\n");
            printf("- A WAV file\n");
            printf("- The word \"left\" or \"right\"\n");
            printf("Both given through standard input (stdin)\n");
            printf("\nOutput ( if WAV file is correctly formatted ):\n");
            printf("- A WAV file streamed to stdout with changes to:\n");
            printf("1. MonoStereo\n");
            printf("2. BlockAlign\n");
            printf("3. BytesPerSec\n");
            printf("4. SizeOfData ( reduced to selected channel only )\n");
            printf("5. SizeOfFile\n");
            printf("\nUsage:\n");
            printf("./soundwave channel [left/right] < input_audio.wav > output_audio.wav\n");
            printf("\nExit Codes:\n");
            printf("0 - Success\n");
            printf("1 - Error, prints message to standard error (stderr)\n");
        }else {
            if(argc != 3 || (strcmp(argv[2], "left") != 0 && strcmp(argv[2], "right") != 0)) return 1;
            return Channel(argv[2]);
        }
    }
    
    // Αν ζητείται μετατροπή της έντασης του ήχου
    if(strcmp(argv[1], "volume") == 0) {
        if(argc == 3 && strcmp(argv[2], "--help") == 0){ // Εκτύπωση manual για διευκόλυνση του χρήστη ( --help )
            printf("Volume Subcommand - Soundwave\n");
            printf("Author : Επαμεινώνδας Παναγιωτακόπουλος (sdi2500151)\n");
            printf("\nDescription:\n");
            printf("- Modifies the volume of the input WAV file\n");
            printf("\nInput:\n");
            printf("- A WAV file\n");
            printf("- A floating point number ( volume multiplier )\n");
            printf("Both given through standard input (stdin)\n");
            printf("\nOutput ( if WAV file is correctly formatted ):\n");
            printf("- A WAV file streamed to stdout with changes to:\n");
            printf("1. SampleData ( ⌊ original * fp_multiplier ⌋ )\n");
            printf("\nUsage:\n");
            printf("./soundwave volume [fp_multiplier] < input_audio.wav > output_audio.wav\n");
            printf("\nExit Codes:\n");
            printf("0 - Success\n");
            printf("1 - Error, prints message to standard error (stderr)\n");
        }else {
            if(argc != 3) return 1;
            double fpMul = atof(argv[2]); // Μετατροπή string σε δεκαδικό ( double )
            return Volume(fpMul);
        }
    }

    // Αν ζητείται παραγωγή ήχου
    if(strcmp(argv[1], "generate") == 0) {
        if(argc == 3 && strcmp(argv[2], "--help") == 0){ // Εκτύπωση manual για διευκόλυνση του χρήστη ( --help )
            printf("Generate Subcommand - Soundwave\n");
            printf("Author : Επαμεινώνδας Παναγιωτακόπουλος (sdi2500151)\n");
            printf("\nDescription:\n");
            printf("- Produces WAV data based on a mathematical function\n");
            printf("\nInput:\n");
            printf("- Optional tagged arguments:\n");
            printf(" --dur Duration Of Audio In Seconds (integer)\n");
            printf(" --sr Sample Rate (integer)\n");
            printf(" --fm Frequency Modulation (floating point)\n");
            printf(" --fc Carrier Frequency (floating point)\n");
            printf(" --mi Modulation Index (floating point)\n");
            printf(" --amp Amplitude (floating point)\n");
            printf("\nOutput:\n");
            printf("- A WAV file streamed to stdout generated using:\n");
            printf("f(t) = ⌊ amp * sin(2πfct - mi * sin(2πfmt)) ⌋, where t stands for Time\n");
            printf("\nUsage:\n");
            printf("./soundwave generate [optional input] > output_audio.wav\n");
            printf("\nExample:\n");
            printf("./soundwave generate --dur 5 --fm 1.2 --fc 300 --mi 100 --amp 15000 > space.wav\n");
            printf("\nExit Codes:\n");
            printf("0 - Success\n");
            printf("1 - Error, prints message to standard error (stderr)\n");
        }else {
            int intDuration = 3;
            int intSr = 44100;
            double fpFm = 2.0;
            double fpFc = 1500.0;
            double fpMi = 100.0;
            double fpAMP = 30000.0;

            // Επαναληπτική ενημέρωση των τιμών με βάση την είσοδο
            for(int i = 2; i < argc; i += 2) {
                // Έλεγχος αν δεν ακολουθεί κανένα δεδομένο μετά τη παράμετρο
                if(i + 1 >= argc) return 1;

                if(strcmp(argv[i], "--dur") == 0) {
                    intDuration = atoi(argv[i + 1]);
                }
                else if(strcmp(argv[i], "--sr") == 0) {
                    intSr = atoi(argv[i + 1]);
                }
                else if(strcmp(argv[i], "--fm") == 0) {
                    fpFm = atof(argv[i + 1]);
                }
                else if(strcmp(argv[i], "--fc") == 0) {
                    fpFc = atof(argv[i + 1]);
                }
                else if(strcmp(argv[i], "--mi") == 0) {
                    fpMi = atof(argv[i + 1]);
                }
                else if(strcmp(argv[i], "--amp") == 0) {
                    fpAMP = atof(argv[i + 1]);
                }
                else {
                    // Λάθος όνομα παραμέτρου
                    return 1;
                }
            }

            // Έλεγχος εγκυρότητας δεδομένων εισόδου
            if(intDuration <= 0 || intSr <= 0) return 1;

            mysound(intDuration, intSr, fpFm, fpFc, fpMi, fpAMP);
            return 0;
        }
    }

    // Αν ζητείται περιγραφή των δυνατοτήτων του προγράμματός ( --help )
    if(argc == 2 && strcmp(argv[1], "--help") == 0) {
        printf("Soundwave - Audio Processing Program\n");
        printf("Author : Επαμεινώνδας Παναγιωτακόπουλος (sdi2500151)\n");
        printf("\nSubcommands:\n");
        printf("- Info    : Print WAV header information and validate structure\n");
        printf("- Rate    : Change playback speed\n");
        printf("- Channel : Keep only one audio channel\n");
        printf("- Volume  : Adjust audio volume\n");
        printf("- Generate: Produce Audio\n");
        printf("\nUsage:\n");
        printf("./soundwave subcommand [input] < input_audio.wav > output_audio.wav\n");
        printf("\nHelp:\n");
        printf("For additional help type \"--help\" after any subcommand\n");
        printf("./soundwave [subcommand] --help\n");
        printf("\nExit Codes:\n");
        printf("0 - Success\n");
        printf("1 - Error\n");
        return 0;
    }

    return 1; // Άκυρη υποεντολή
}