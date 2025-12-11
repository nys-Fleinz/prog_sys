#include <sys/stat.h>
#include <stdio.h>
#include <fcntl.h>
#include <dirent.h>


void afficher_infos(const char *fichier);
char type_fichier(struct stat s);
void afficher_repertoire(const char *chemin);

int main(int argc, char* argv[])
{
    if(argc != 2) {
        fprintf(stderr, "Erreur d'argument: ls <fichier>");
        return 1;
    }
    if(opendir(argv[1]) != NULL) {
        afficher_repertoire(argv[1]);
        return 0;
    }
    afficher_infos(argv[1]);
    return 0;
}


void afficher_infos(const char *fichier)
{
    struct stat s;
    if(stat(fichier, &s) == -1) {
        perror("Erreur en lisant les données fichier.");
        return;
    }

    printf("%c %o %u %u %ld %s\n",
        type_fichier(s),
        s.st_mode & ( S_IRWXU | S_IRWXG | S_IRWXO),
        s.st_uid,
        s.st_gid,
        s.st_size,
        fichier
    );
}

char type_fichier(struct stat s)
{
    if(S_ISREG(s.st_mode) == 1) return '-';
    if(S_ISDIR(s.st_mode) == 1) return 'd';
    if(S_ISLNK(s.st_mode) == 1) return 'l';
    return '?';
}

void afficher_repertoire(const char *chemin)
{
    DIR *directory = opendir(chemin);
    if(directory == NULL) {
        perror("Aucun dossier trouvé.");
    }

    struct dirent *dir;
    while((dir = readdir(directory)) != NULL) {
        char full_path[1024];
	    snprintf(full_path, 1024, "%s/%s", chemin, dir->d_name);
        afficher_infos(full_path);
    }
}