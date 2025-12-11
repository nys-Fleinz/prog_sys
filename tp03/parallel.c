#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <dirent.h>
#include <string.h>

int afficher_infos(const char *chemin) {
    struct stat st;
    if (lstat(chemin, &st) == -1) {
        perror("lstat");
        return -1;
    }

    char type = '?';
    if (S_ISREG(st.st_mode)) type = '-';
    else if (S_ISDIR(st.st_mode)) type = 'd';
    else if (S_ISLNK(st.st_mode)) type = 'l';

    printf("%c %o %d %d %ld %s\n",
           type,
           st.st_mode & 0777,
           st.st_uid,
           st.st_gid,
           st.st_size,
           chemin);

    return 0;
}

int afficher_repertoire(const char *chemin) {
    DIR *d = opendir(chemin);
    if (d == NULL) {
        perror("opendir");
        return -1;
    }

    struct dirent *entry;
    char chemin_complet[1024];

    while ((entry = readdir(d)) != NULL) {
        snprintf(chemin_complet, sizeof(chemin_complet), "%s/%s", chemin, entry->d_name);
        afficher_infos(chemin_complet);
    }

    closedir(d);
    return 0;
}

void traiter(const char *chemin) {
    afficher_repertoire(chemin);
}

int lancer_traitement(const char *chemin) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        traiter(chemin);
        exit(0);
    }

    return pid;
}

int main(int argc, char *argv[]) {
    int i;
    int status;

    for (i = 1; i < argc; i++) {
        if (lancer_traitement(argv[i]) == -1) {
            return 1;
        }
    }

    for (i = 1; i < argc; i++) {
        wait(&status);
    }

    printf("Enfant terminé\n");

    return 0;
}