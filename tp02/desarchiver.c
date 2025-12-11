#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

#define TAILLE_TAMPON 4096

// Copie un fichier désigné par le descripteur source
// dans un fichier désigné par le descripteur destination en copiant taille octets
// retourne le nombre d'octets copiés en cas de succès, -1 en cas d'erreur
int copier(int source, int destination, int taille);

// Extrait le prochain fichier contenu dans l'archive. Si un fichier
// portant le même nom que celui indiqué dans l'archive existe déjà il
// doit être écrasé.
//
// Retourne -1 en cas d'erreur et le nombre d'octets du fichier
// extrait en cas de succès

int extrait_fichier(int fd_archive);

// Extrait l'archive dans le répertoire courant.
//
// Retourne -1 en cas d'erreur, le nombre de fichiers créés en cas de
// succès.
int extrait_archive(const char *archive);

int main(int argc, char* argv[]) 
{
    if(argc != 2) {
        perror("Il faut un nom d'archive à la suite. EX: desarchiveur monArchive.arch");
        return -1;
    }
    printf("%d\n", extrait_archive((argv[1])));
}


int copier(int source, int destination, int taille)
{
    char tampon[TAILLE_TAMPON];
    int octets_a_lire;

    int total_octets_copies = 0; 
    
    ssize_t status_read;
    ssize_t status_write;

    while(total_octets_copies < taille) { 
        int octets_restants = taille - total_octets_copies;

        if(octets_restants < TAILLE_TAMPON) octets_a_lire = octets_restants;
        else octets_a_lire = TAILLE_TAMPON;

        status_read = read(source, tampon, octets_a_lire);

        if(status_read == -1) {
            perror("Erreur: read");
            return -1;
        }
        if(status_read == 0) {
            fprintf(2,"Erreur: EOF");
            return -1; 
        }

        status_write = write(destination, tampon, status_read);

        if(status_write == -1) {
            perror("Erreur: write");
            return -1;
        }

        total_octets_copies += status_write;
    }
    return total_octets_copies;
}

int extrait_fichier(int fd_archive) {
    uint8_t taille_nom;
    int retour = read(fd_archive, &taille_nom, sizeof(uint8_t));
    
    if (retour <= 0) {
        perror("Erreur lecture taille_nom");
        return -1;
    }

    char nom_fichier[UINT8_MAX + 1]; //256
    retour = read(fd_archive, nom_fichier, taille_nom);
    nom_fichier[taille_nom] = '\0';


    if (retour <= 0) {
        perror("Erreur lecture nom_fichier");
        return -1;
    }

    uint64_t taille_fichier;
    read(fd_archive, &taille_fichier, sizeof(uint64_t));


    if (retour <= 0) {
        perror("Erreur lecture taille_fichier");
        return -1;
    }

    int new_file = open(nom_fichier, O_WRONLY | O_CREAT, 0644);
    if(new_file == -1) {
        perror("Impossible de créer le fichier");
        return -1;
    }

    int status = copier(fd_archive, new_file, taille_fichier);
    close(new_file);

    printf("Nom du fichier: %s \nOctets lus: %d\n\n", nom_fichier, status);
    
    return taille_nom;
}

int extrait_archive(const char *archive) {
    int arch_file = open(archive, O_RDONLY);
    
    uint32_t nb_fichier;
    if(read(arch_file, &nb_fichier, sizeof(uint32_t)) != sizeof(uint32_t)) {
        perror("Le fichier n'est pas une archive");
        return -1;
    }

    int status;

    for (uint32_t i = 0; i < nb_fichier; i++)
    {
        status = extrait_fichier(arch_file);
        if(status < 0) {
            perror("Erreur lors du désarchivage");
            return -1;
        }
    }
    return status;
}