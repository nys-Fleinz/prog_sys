#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include"ligne_commande.h"
#include<linux/limits.h>
#include<bits/local_lim.h>
#include<sys/wait.h>

void afficher_prompt()
{
    char hostname[HOST_NAME_MAX+1];
    if(gethostname(hostname, sizeof(hostname)) == -1) {
        perror("Erreur: Impossible de récupérer le hostname");
    }

    char* username = getenv("USER");
    if(username == NULL) {
        fprintf(stderr, "Erreur: Impossible de récupérer la variable $USER");
    }

    char cwd[PATH_MAX+1];
    if(getcwd(cwd, sizeof(cwd)) == NULL) {
        fprintf(stderr, "Erreur: Impossible de récupérer le chemin actif");
    }
    
    printf("%s@%s %s$ ", username, hostname, cwd);
    fflush(stdout);
}

void execute_ligne_commande(char ***commandes, int nb, int arriere_plan) {
    if(commandes == NULL) return;
    if(arriere_plan == -1) fprintf(stderr, "Erreur flag background task");

    pid_t enfant = fork();
    if(enfant == 0) {
        execvp(commandes[0][0], commandes[0]);
        perror("Erreur");
        exit(EXIT_FAILURE);
    }

    if(arriere_plan) {
        printf("[PID %d] Processus '%s' lancé en arrière plan\n", enfant, commandes[0][0]);
    } else {
        waitpid(enfant, NULL, 0);
    }
    libere(commandes);
}

int main(int argc, char const *argv[])
{
    system("clear");
    int flag;
    int nb;
    while(1) {
        afficher_prompt();
        char ***cmd = ligne_commande(&flag, &nb);
        execute_ligne_commande(cmd, nb, flag);
    }
    return 0;
}
