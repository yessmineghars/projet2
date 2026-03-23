#include<stdio.h>
#include<conio.h>
#include<string.h>
#include<stdlib.h>
struct info {
	char nom[20], prenom[20], num[8], DDN[10], adresse[25], email[30], pays[15], fnt[20], soc[20],mdp[20];
};
struct mg {
	char nom[20], fax[20], num[8], tim[10], adresse[25];
};
void main() {
	char user[20];
	void Menu_f(), Menu_g(), quitter(), inscric(), loginC(), loginF(), inscrif();
	do {
		printf("Bienvenue ! veuillez saisir un mode-utilisateur et si vous voulez quittter entez -quitter- \nVous etes client / fournisseur / gestionnaire: \n");
		scanf("%s", user);
		if (strcmp(user, "client") != 0 && strcmp(user, "fournisseur") != 0 && strcmp(user, "gestionnaire") != 0 && strcmp(user, "quitter") != 0) {
			printf("Utilisateur invalide");
		}
	}while (strcmp(user, "client") != 0 && strcmp(user, "fournisseur") != 0 && strcmp(user, "gestionnaire") != 0 && strcmp(user, "quitter") != 0);
	char choix = user[0];
	int c;
	switch (choix) {
	case 'c':printf("1-Inscription\n2-Se connecter\nEntre votre choix: "); scanf("%d", &c);
		if (c == 1) {
			inscric();
		}
		else {
			loginC();
		}; break;
	case 'f':printf("1-Inscription\n2-Se connecter\nEntre votre choix: "); scanf("%d", &c);
		if (c == 1) {
			inscrif();
		}
		else {
			loginF();
		}; break;
	case 'g':
		char mot[30];
		do{
			printf("Donner le mot de passe: ");
			scanf("%s", mot);
		} while ((strcmp("YESSMINE1234", mot) != 0));
		Menu_g();
		break;
	case 'q':quitter(); break;
	}
	_getch();
}
void quitter() {//quitter le console
	exit(-1);
}
void loginC() {
	void Menu_c();
	int trouve(char[50]);
	char nom[20], mdp[20];
	printf("Entrer votre nom: "); scanf("%s", nom);
	printf("Entrer votre mot de passe: "); scanf("%s", mdp);
	char ligne[50] = "";
	strcat(ligne, nom);
	strcat(ligne, "*");
	strcat(ligne, mdp);
	if (trouve(ligne) == 0) {
		Menu_c();
	}
	else {
		printf("svp!Entrer votre nom correctement: "); scanf("%s", nom);
		printf("svp!Entrer votre mot de passe correctement: "); scanf("%s", mdp);
	}
		
}
void loginF() {
	void Menu_f();
	int trouve(char[50]);
	FILE* fmot;
	fmot = fopen("client.txt", "r");
	char nom[20], mdp[20];
	printf("Entrer votre nom: "); scanf("%s", nom);
	printf("Entrer votre mot de passe: "); scanf("%s", mdp);
	char ligne[50] = "";
	strcat(ligne, nom);
	strcat(ligne, "*");
	strcat(ligne, mdp);
	if (trouve(ligne) == 0) {
		Menu_f();
	}
	else {
		printf("svp!Entrer votre nom correctement: "); scanf("%s", nom);
		printf("svp!Entrer votre mot de passe correctement: "); scanf("%s", mdp);
	}

}
int trouve(char ligne[50]) {
	FILE* fmot;
	fmot = fopen("listec.txt", "r");	
	if (fmot == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
		exit(-1);
	}
	while(!(feof(fmot))){
		char ligne1[50];
		if (fscanf(fmot, "%s", ligne1) == 1) {
			if (strcmp(ligne, ligne1) == 0) {
				printf("Connexion verifiee\n");
				fclose(fmot);
				return 0;
			}
		}
	}
	fclose(fmot);
	return -1;
}
void Menu_c() {
	int c;
	void inscric(), achat(), facture(), comptec();
	printf("-----------------Menu du client-------------------\n");
	printf("1-Achat de produit\n2-Demande de facture\n3-Cosultation de compte\n4-Quitter\nEntrer votre choix: ");
	scanf_s("%d", &c);
	switch (c) {
	case 1:achat(); break;
	case 2:facture(); break;
	case 3:comptec(); break;
	case 4:quitter(); break;
	default:printf("Choix invalide");
	}

}
void Menu_f() {
	int c;
	void inscrif(), comptef(), valid();
	printf("-----------------Menu du fournisseur-------------------\n");
	printf("1-Consultation du compte\n2-Validation des commandes\n3-Quitter\n4-Messages recus:\nEntrer votre choix: ");
	scanf_s("%d", &c);
	switch (c) {
	case 1: comptef(); break;
	case 2: valid(); break;
	case 3:quitter(); break;
	case 4:FILE * fc;
		char ligne[20];
		fc = fopen("commande.txt", "r+");
		fscanf(fc, "%s", ligne); printf("%s", ligne); fclose(fc); break;
	default:printf("Choix invalide!");
	}
}
void Menu_g() {
	int c;
	char ligne[20];
	void magasin(), client(), four(), prod(), stock(), commande();
	printf("-----------------Menu du gestionnaire-------------------\n");
	printf("1-Enregistrer et modifier les informations du magasin\n2-Gerer les clients\n3-Gerer les fournisseurs\n4-Gerer les produits\n5-Consulter un tableau de bord des stocks\n6-Passer des commandes auprès des fournisseurs\n7-Quitter\n9-Messages recus\nEntrer votre choix: ");
	scanf_s("%d", &c);
	switch (c) {
	case 1: magasin(); break;
	case 2: client(); break;
	case 3: four(); break;
	case 4: prod(); break;
	case 5: stock(); break;
	case 6: commande(); break;
	case 7:quitter(); break;
	case 8:FILE *msg;
		msg = fopen("message.txt", "r+");
		fscanf(msg, "%s", ligne);
		printf("%s", ligne);
		fclose(msg);

		break;

	default:printf("Choix invalide!");
	}
	
}
void inscric() {//inscription des clients
	FILE* fi, * fmot, * fi1;
	int c;
	fi = fopen("client.txt", "a+");
	fmot= fopen("listec.txt", "a+");
	fi1 = fopen("client1.txt", "w+");
	if (fi == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	if (fmot == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	if (fi1 == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	struct info cl1;
	printf("Nom: "); scanf("%s", cl1.nom);
	printf("Prenom: "); scanf("%s", cl1.prenom);
	printf("Numero de telephone: "); scanf("%s", cl1.num);
	printf("Adresse: "); scanf("%s", cl1.adresse);
	printf("Adresse email: "); scanf("%s", cl1.email);
	printf("Date de naissance: "); scanf("%s", cl1.DDN);
	printf("Pays: "); scanf("%s", cl1.pays);
	printf("Fonction: "); scanf("%s", cl1.fnt);
	printf("Societe: "); scanf("%s", cl1.soc);
	printf("Veuillez introduire un mot de passe: "); scanf("%s", cl1.mdp);
	fprintf(fi1, " %s\n", cl1.nom);
	fprintf(fi1, " %s\n", cl1.prenom);
	fprintf(fi1, " %s\n", cl1.num);
	fprintf(fi1, " %s\n", cl1.adresse);
	fprintf(fi1, " %s\n", cl1.email);
	fprintf(fi1, " %s\n", cl1.DDN);
	fprintf(fi1, " %s\n", cl1.pays);
	fprintf(fi1, " %s\n", cl1.fnt);
	fprintf(fi1, " %s\n", cl1.soc);
	fprintf(fi1, " %s\n", cl1.mdp);
	printf("Informations enregistrees avec succes");
	fprintf(fi, "\n%s %s", cl1.nom, cl1.prenom);
	char ligne[50] = "";
	strcat(ligne, cl1.nom);
	strcat(ligne, "*");
	strcat(ligne, cl1.mdp);
	fprintf(fmot, "%s\n", ligne);
	fclose(fi);
	fclose(fi1);
	fclose(fmot);
	printf("\nChoisir:\n1-Quitter\n2-Login\n");
	scanf_s("%d", &c);
	switch (c) {
	case 1: quitter(); break;

	case 2: loginC(); break;
	}
}

void comptec(){ //compte du client
	FILE *fi1;
	fi1 = fopen("client1.txt", "r");
	if (fi1 == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	struct info cl1;
	while(!(feof(fi1))){
		
		fscanf(fi1, "%s\n", cl1.nom);
		fscanf(fi1, "%s\n", cl1.prenom);
		fscanf(fi1, "%s\n", cl1.num);
		fscanf(fi1, "%s\n", cl1.adresse);
		fscanf(fi1, "%s\n", cl1.email);
		fscanf(fi1, "%s\n", cl1.DDN);
		fscanf(fi1, "%s\n", cl1.pays);
		fscanf(fi1, "%s\n", cl1.fnt);
		fscanf( fi1, "%s\n", cl1.soc);
		printf( "Nom: %s\n", cl1.nom);
		printf( "Prenom: %s\n", cl1.prenom);
		printf( "Numero de telephone: %s\n", cl1.num);
		printf( "Adresse: %s\n", cl1.adresse);
		printf( "Adresse email: %s\n", cl1.email);
		printf( "Date de naissance: %s\n", cl1.DDN);
		printf("Pays: %s\n", cl1.pays);
		printf( "Fonction: %s\n", cl1.fnt);
		printf("Societe: %s\n", cl1.soc);
	}
	fclose(fi1);
	int c;
	printf("\nChoisir:\n1-Quitter\n2-Login\n");
	scanf_s("%d", &c);
	switch (c) {
	case 1: quitter(); break;
	case 2: Menu_c(); break;
	}
}
void achat() {//achat du client
	void message();
	FILE* fpenstock, * facture,*date;
	fpenstock = fopen("listep.txt", "r+");
	facture = fopen("facture.txt", "a+");
	date = fopen("date.txt", "w+");
	char ligne[100], nom[20];
	int qt1, qt;
	if (fpenstock == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}if (facture == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}if (date == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	while (!(feof(fpenstock))) {
		fscanf(fpenstock, "%s", ligne);
		printf("%s", ligne);
	}
	printf("\nEntrer le nom de produit: ");
	scanf("%s", nom);
	printf("Entrer la quantite souhaitee: ");
	scanf("%s", &qt1);
	fscanf(fpenstock, "%d", &qt);
	if (qt < qt1) {
		FILE* msg;
		msg = fopen("message.txt", "a+");
		printf("DONNER LE NOM du produit fini: ");
		scanf(" % s", nom);
		fprintf(msg, "%s\n", nom);
		fclose(msg);
	}
	qt = qt - qt1;
	fprintf(facture, "nom du produit= %s\n", nom);
	fprintf(facture, "quantité du produit= %s\n", qt1);
	printf("Donner la date= ");
	char date1[20];
	scanf("%s", date1);
	fprintf(date, "%s", date1);
	fclose(fpenstock);
	fclose(facture);
	fclose(date);
	Menu_c();
}
void message() {
	printf("La quantite de produits est insuffisante");
}
void facture() {//facture de client
	printf("============Facture============");
	FILE* fi, * fm, * date, * fp1;
	fi = fopen("client1.txt", "r");
	fm = fopen("magasin.txt", "r");
	date = fopen("magasin.txt", "r");
	fp1 = fopen("prod.txt", "r");
	if (fi == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}if (fm == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	if (date == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	if (fp1 == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	char ligne[50];
	while (!(feof(fi))) {
		fscanf(fi, "%s", ligne);
		printf("%s", ligne);
	}
	while (!(feof(fm))) {
		fscanf(fm, "%s", ligne);
		printf("%s", ligne);
	}
	while (!(feof(date))) {
		fscanf(date, "%s", ligne);
		printf("%s", ligne);
	}
	while (!(feof(fp1))) {
		fscanf(fp1, "%s", ligne);
		printf("%s", ligne);
	}
	Menu_c();
}
void inscrif() {//inscription des fournisseurs
	int c;
	FILE* ff1, * ff, * fmot;//fichier fournisseur
	ff1 = fopen("four1.txt", "a+");
	ff = fopen("four.txt", "a");//liste des fournisseurs
	fmot = fopen("listec.txt", "a");
	if (ff1 == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	if (ff== NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	struct info four1;
	void quitter(), Menu_f();
	printf("Nom: "); scanf("%s", four1.nom);
	printf("Prenom: "); scanf("%s", four1.prenom);
	printf("Numero de telephone: "); scanf("%s", four1.num);
	printf("Adresse: "); scanf("%s", four1.adresse);
	printf("Adresse email: "); scanf("%s", four1.email);
	printf("Date de naissance: "); scanf("%s", four1.DDN);
	printf("Pays: "); scanf("%s", four1.pays);
	printf("Fonction: "); scanf("%s", four1.fnt);
	printf("Societe: "); scanf("%s", four1.soc);
	printf("Veuillez saisir un mot de passe: ");
	char mdp[20];
	scanf("%s",mdp);
	fprintf(ff1, "%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n", four1.nom, four1.prenom, four1.num, four1.adresse, four1.email, four1.DDN, four1.pays, four1.fnt, four1.soc);
	printf("Informations enregistrees avec succes");
	fprintf(ff, "%s %s", four1.nom, four1.prenom);
	fprintf(fmot, "%s*%s", four1.nom, mdp);
	printf("\nChoisir:\n1-Quitter\n2-Login\n");
	scanf_s("%d", &c);
	fclose(ff1);
	fclose(ff);
	fclose(fmot);
	switch (c) {
	case 1: quitter(); break;
	case 2: loginF(); break;
	}
	
}
void comptef() {//compte du fournisseur
	FILE* ff1;
	ff1 = fopen("four1.txt", "r");
	if (ff1 == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	struct info four1;
	while (!(feof(ff1))) {
		fscanf(ff1, "%s\n", four1.nom);
		fscanf(ff1, "%s\n", four1.prenom);
		fscanf(ff1, "%s\n", four1.num);
		fscanf(ff1, "%s\n", four1.adresse);
		fscanf(ff1, "%s\n", four1.email);
		fscanf(ff1, "%s\n", four1.DDN);
		fscanf(ff1, "%s\n", four1.pays);
		fscanf(ff1, "%s\n", four1.fnt);
		fscanf(ff1, "%s\n", four1.soc);
		printf("Nom: %s\n", four1.nom);
		printf("Prenom: %s\n", four1.prenom);
		printf("Numero de telephone: %s\n", four1.num);
		printf("Adresse: %s\n", four1.adresse);
		printf("Adresse email: %s\n", four1.email);
		printf("Date de naissance: %s\n", four1.DDN);
		printf("Pays: %s\n", four1.pays);
		printf("Fonction: %s\n", four1.fnt);
		printf("Societe: %s\n", four1.soc);
	}
	fclose(ff1);
	int c;
	printf("\nChoisir:\n1-Quitter\n2-Login\n");
	scanf_s("%d", &c);
	switch (c) {
	case 1: quitter(); break;
	case 2: Menu_f(); break;
	}
	Menu_c();
}
//validation des commande
void valid() {
	FILE* fc, * fstock, * fv;
	char produit[50], produit_stock[50];
	int quantite_commande, quantite_disponible, nouvelle_quantite;
	float prix_unitaire, nouveau_prix;

	// Ouvrir le fichier des commandes (lecture)
	fc = fopen("commande.txt", "r");
	if (fc == NULL) {
		printf("Erreur lors de l'ouverture du fichier des commandes.\n");
		perror("fopen");
	}

	// Ouvrir le fichier des stocks (lecture/écriture temporaire)
	fstock = fopen("listep.txt", "r");
	if (fstock == NULL) {
		printf("Erreur lors de l'ouverture du fichier des stocks.\n");
		perror("fopen");
		fclose(fc);
	}

	// Créer un fichier temporaire pour mettre à jour les stocks
	FILE* temp_stock = fopen("temp_listep.txt", "w");
	if (temp_stock == NULL) {
		printf("Erreur lors de la création du fichier temporaire des stocks.\n");
		perror("fopen");
		fclose(fc);
		fclose(fstock);
	}

	// Ouvrir (ou créer) le fichier des commandes validées (écriture)
	fv = fopen("commandes_validees.txt", "a");
	if (fv == NULL) {
		printf("Erreur lors de l'ouverture du fichier des commandes validées.\n");
		perror("fopen");
		fclose(fc);
		fclose(fstock);
		fclose(temp_stock);
	}

	printf("=== Validation des commandes ===\n");

	while (fscanf(fc, "%s %d %f", produit, &quantite_commande, &prix_unitaire) == 3) {
		// Rechercher le produit dans le stock
		rewind(fstock); // Revenir au début du fichier des stocks
		int trouve = 0;

		while (fscanf(fstock, "%s %d", produit_stock, &quantite_disponible) == 2) {
			if (strcmp(produit, produit_stock) == 0) {
				trouve = 1;
				break;
			}
		}

		if (!trouve) {
			printf("Erreur : Produit '%s' non trouvé dans le stock !\n", produit);
			continue; // Passer à la commande suivante
		}

		// Afficher les détails de la commande
		printf("Produit : %s | Quantité commandée : %d | Prix unitaire : %.2f\n", produit, quantite_commande, prix_unitaire);
		printf("Quantité disponible en stock : %d\n", quantite_disponible);

		// Validation de la commande
		int choix;
		printf("Voulez-vous valider cette commande ? (1 = Oui, 0 = Non) : ");
		scanf("%d", &choix);

		if (choix == 1) {
			// Ajuster la quantité livrée
			printf("Entrer la quantité à livrer (maximum %d) : ", quantite_disponible);
			scanf("%d", &nouvelle_quantite);

			if (nouvelle_quantite > quantite_disponible) {
				printf("Erreur : La quantité livrée ne peut pas dépasser la quantité disponible.\n");
				nouvelle_quantite = quantite_disponible;
			}

			// Ajuster le prix unitaire
			printf("Prix unitaire actuel : %.2f\n", prix_unitaire);
			printf("Entrer le nouveau prix unitaire (ou le même) : ");
			scanf("%f", &nouveau_prix);

			// Mettre à jour le fichier temporaire des stocks
			quantite_disponible -= nouvelle_quantite;
			fprintf(temp_stock, "%s %d\n", produit_stock, quantite_disponible);

			// Enregistrer la commande validée
			fprintf(fv, "%s %d %.2f\n", produit, nouvelle_quantite, nouveau_prix);
			printf("Commande validée et enregistrée.\n");
		}
		else {
			// Copier les données du stock inchangées
			fprintf(temp_stock, "%s %d\n", produit_stock, quantite_disponible);
			printf("Commande ignorée.\n");
		}
	}

	// Copier les données restantes dans le fichier temporaire
	rewind(fstock);
	while (fscanf(fstock, "%s %d", produit_stock, &quantite_disponible) == 2) {
		fprintf(temp_stock, "%s %d\n", produit_stock, quantite_disponible);
	}

	// Fermer les fichiers
	fclose(fc);
	fclose(fstock);
	fclose(fv);
	fclose(temp_stock);

	// Remplacer le fichier des stocks par le fichier temporaire
	remove("listep.txt");
	rename("temp_listep.txt", "listep.txt");

	printf("Validation des commandes terminée.\n");
}
void magasin() {//info de magasin
	FILE* fm;//fichier magasin
	fm = fopen("magasin.txt", "w");
	if (fm == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
	}
	int c;
	struct mg mg1;
	printf("Choisir:\n1-Enregistrer\n2-Modifier\n");
	scanf_s("%d", &c);
	switch (c) {
	case 1: printf("Nom: "); scanf("%s", mg1.nom);
		printf("Adresse: "); scanf("%s", mg1.adresse);
		printf("fax: "); scanf("%s", mg1.fax);
		printf("Numéro de téléphone: "); scanf("%s", mg1.num);
		printf("Valeur de timbre fiscal: "); scanf("%s", mg1.tim);
		fprintf(fm, "%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n", mg1.nom, mg1.adresse, mg1.num, mg1.fax, mg1.tim);
		printf("Informations enregistrées avec succés");
		fclose(fm); break;
	case 2: printf("Donner les nouvelles informations: ");
		printf("Nom: "); scanf("%s", mg1.nom);
		printf("Adresse: "); scanf("%s", mg1.adresse);
		printf("fax: "); scanf("%s", mg1.fax);
		printf("Numéro de téléphone: "); scanf("%s", mg1.num);
		printf("Valeur de timbre fiscal: "); scanf("%s", mg1.tim);
		fprintf(fm, "%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n", mg1.nom, mg1.adresse, mg1.num, mg1.fax, mg1.tim);
		printf("Informations enregistrées avec succés");
		fclose(fm); break;
	}
	Menu_g();
} 
void client() {//gerer les clients
	int c;
	char nom[30];
	FILE* fi, * finew;
	printf("1-Ajout\n2-Suppression\n3-recherche\n4-Affichage\n");
	printf("Entrer votre choix: "); 
	scanf("%d", &c);
	char ligne[30];
	switch (c) {
	case 1:inscric(); break;
	case 2:
		fi = fopen("client.txt", "r+");
		finew = fopen("newclient.txt", "a+");
		if (fi == NULL) {
			printf("Erreur lors de l’ouverture du fichier");
			perror("fopen");
		}
		if (finew == NULL) {
			printf("Erreur lors de l’ouverture du fichier");
			perror("fopen");
		}//le nouveau fichier des clients
		printf("Donner le nom a supprimer: ");
		scanf("%s", nom);
		while (!(feof(fi))) {
			fscanf(fi, "%s", ligne);
			if (strcmp(nom, ligne) != 0) {
				fprintf(finew, "%s", ligne);
			}fclose(fi); fclose(finew); remove("client.txt");
			fi = fopen("client.txt", "a+");
			finew = fopen("newclient.txt", "r");
			while (!(feof(finew))) {
				fscanf(finew, "%s", ligne); fprintf(fi, "%s", ligne);
			}
			printf("Operation validee\n"); fclose(fi); fclose(finew);
			remove("newclient.txt");
			fi = fopen("client.txt", "r");
			while (!(feof(fi))) {
				fscanf(fi, "%s", ligne);
				printf("%s  ", ligne);
			}fclose(fi); break;
	case 3:
		fi = fopen("client.txt", "r+");
		if (fi == NULL) {
			printf("Erreur lors de l’ouverture du fichier");
			perror("fopen");
		}
		printf("Donner le nom a rechercher: "); scanf("%s", nom);
		while (!(feof(fi))) {
			while (strcmp(nom, ligne) != 0) {
				fscanf(fi, "%s", ligne);
				if (strcmp(nom, ligne) == 0) {
					printf("Utilisateur trouve"); break;
				}
				else {
					printf("Utilisateur introuvable"); break;
				}
			}
		}; fclose(fi); break;
	case 4:fi = fopen("client.txt", "r+");
		if (fi == NULL) {
			printf("Erreur lors de l’ouverture du fichier");
			perror("fopen");
		}
		while (!feof(fi)) {
			fscanf(fi, "%s", ligne);
			printf("%s\n", ligne);
		};  fclose(fi); break;
		Menu_g();
		}
	}

}
void four() {//gerer les fournisseurs
	int c;
	char nom[30];
	FILE* ff, * ffnew;
	printf("1-Ajout\n2-Suppression\n3-recherche\n4-Affichage\n");
	printf("Entrer votre choix: ");
	scanf("%d", &c);
	char ligne[50];
	switch (c) {
	case 1:inscrif(); break;
	case 2:ff = fopen("four.txt", "r+");
		ffnew = fopen("newfour.txt", "a+");
		if (ff == NULL) {
			printf("Erreur lors de l’ouverture du fichier");
			perror("fopen");
		}
		if (ffnew == NULL) {
			printf("Erreur lors de l’ouverture du fichier");
			perror("fopen");
		}//le nouveau fichier des clients
		printf("Donner le nom a supprimer: "); scanf("%s", nom);
		while (!(feof(ff))) {
			fscanf(ff, "%s", ligne);
			if(strcmp(nom, ligne) != 0) {
				fprintf(ffnew, "%s", ligne);
			}
		}fclose(ff); fclose(ffnew); remove("four.txt");
		ff = fopen("four.txt", "a+");
		ffnew = fopen("newfour.txt", "r");
		while (!(feof(ffnew))) {
			fscanf(ffnew, "%s", ligne); fprintf(ff, "%s", ligne);
		}
		printf("Operation validee"); fclose(ff); fclose(ffnew);
		remove("newfour.txt");
		ff = fopen("four.txt", "r");
		while (!(feof(ff))) {
			fscanf(ff, "%s", ligne);
			printf("%s\n", ligne);
		}fclose(ff); break;

		
	case 3:ff = fopen("four.txt", "r+");
		printf("Donner le nom a rechercher: "); scanf("%s", nom);
		while (!(feof(ff))) {
			while (strcmp(nom, ligne) != 0) {
				fscanf(ff, "%s", ligne);
				if (strcmp(nom, ligne) == 0) {
					printf("Utilisateur trouve"); break;
				}
				else {
					printf("Utilisateur introuvable"); break;
				}
			}
		}; fclose(ff); break;
	case 4: ff = fopen("four.txt", "r+");
		while (!feof(ff)) {
			fscanf(ff, "%s", ligne);
			printf("%s", ligne);
		}; fclose(ff); break;
	}
	Menu_g();
}
void prod() {//gerer les produits
	int c;
	char nom[30];
	FILE* fp1, * fp, * fpnew, * fpenstock;
	fp = fopen("produit.txt", "a+");
	fpnew = fopen("newprod.txt", "a+");//le nouveau fichier des produits
	fpenstock = fopen("listep.txt", "a+");//liste de produit en stock
	fp1 = fopen("prod.txt", "a+");
	if (fp == NULL) {
		printf("Erreur lors de l ouverture du fichier");
		perror("fopen");
	}
	if (fpnew == NULL) {
		printf("Erreur lors de l ouverture du fichier");
		perror("fopen");
	}
	if (fp1 == NULL) {
		printf("Erreur lors de l ouverture du fichier");
		perror("fopen");
	}
	if (fpenstock == NULL) {
		printf("Erreur lors de l ouverture du fichier");
		perror("fopen");
	}
	printf("1-Ajout\n2-Suppression\n3-recherche\n4-Affichage\n");
	printf("Entrer votre choix: ");
	scanf("%d", &c);
	char ligne[50],id[20],marque[15];
	int prixa, prixv, qt, tva;
	switch (c) {
	case 1:
		printf("Donner le nom de produit: "); scanf("%s", nom);
		printf("Donner le ID: "); scanf("%s", id); 
		printf("Donner la marque: "); scanf("%s", marque); 
		printf("Donner le prix d'achat de produit: "); scanf("%d", &prixa);  
		printf("Donner le prix de vente de produit: "); scanf("%d", &prixv);
		printf("Donner la quantite de produit disponible: "); scanf("%d", &qt); 
		printf("Donner le pourcentage de tva de produit: "); scanf("%d", &tva); 
		fprintf(fp1, " % s", nom);
		fprintf(fp1, " % s", id);
		fprintf(fp1, " % s", marque);
		fprintf(fp1, " % d", &prixa);
		fprintf(fp1, " % d", &prixv);
		fprintf(fp1, " % d", &qt);
		fprintf(fp1, " % d", &tva);
		fprintf(fp, "%s", nom); 
		fprintf(fpenstock, "%s  %d", nom, qt); fclose(fp1); fclose(fp); fclose(fpenstock); fclose(fpnew); printf("Produit Enregistre"); break;
	case 2:
		fp = fopen("produit.txt", "r+");
		fpnew = fopen("newprod.txt", "a+");//le nouveau fichier des clients
		printf("Donner le nom a supprimer: "); scanf("%s", nom);
		if (fp == NULL) {
			printf("Erreur lors de l ouverture du fichier");
			perror("fopen");
		}
		if (fpnew == NULL) {
			printf("Erreur lors de l ouverture du fichier");
			perror("fopen");
		}
		while (!(feof(fp))) {
			fscanf(fp, "%s", ligne);
			if(strcmp(nom, ligne) != 0) {
				fprintf(fpnew, "%s", ligne);
			}
		}fclose(fp); fclose(fpnew); remove("produit.txt");
		fp = fopen("produit.txt", "a+");
		fpnew = fopen("newprod.txt", "r");
		while (!(feof(fpnew))) {
			fscanf(fpnew, "%s", ligne); fprintf(fp, "%s", ligne);
		}
		printf("Operation validee"); fclose(fp); fclose(fpnew);
		remove("newprod.txt");
		fp = fopen("produit.txt", "r");
		while (!(feof(fp))) {
			fscanf(fp, "%s", ligne);
			printf("%s\n", ligne);
		}fclose(fp); break;

		
	case 3:fp = fopen("produit.txt", "r");
		if (fp == NULL) {
			printf("Erreur lors de l ouverture du fichier");
			perror("fopen");
		}
		printf("Donner le nom a rechercher: "); scanf("%s", nom);
		while (!(feof(fp))) {
			while (strcmp(nom, ligne) != 0) {
				fscanf(fp, "%s", ligne);
				if (strcmp(nom, ligne) == 0) {
					printf("Produit trouve"); break;
				}
				else {
					printf("Produit introuvable"); break;
				}
			}
		}; fclose(fp); break;
	case 4:fp = fopen("produit.txt", "r+");
		if (fp == NULL) {
			printf("Erreur lors de l ouverture du fichier");
			perror("fopen");
		}
		while (!feof(fp)) {
		fscanf(fp, "%s", ligne);
		printf("%s", ligne);
	}; fclose(fp); break;
	}
	Menu_g();
}
void stock() {//tableau de stock
	FILE* fpenstock, * fi, * ff;
	char ligne[60];
	fpenstock = fopen("listep.txt", "r");
	fi = fopen("client.txt", "r");
	ff = fopen("four.txt", "r");
	if (fpenstock == NULL) {
		printf("Erreur lors de l’ouverture du fichier");
		perror("fopen");
		exit(-1);
	}
	while (!(feof(fpenstock))) {
		fscanf(fpenstock, "%s", ligne);
		printf("%s", ligne);
	}
	while (!(feof(fi))) {
		fscanf(fi, "%s", ligne);
		printf("%s", ligne);
	}
	while (!(feof(ff))) {
		fscanf(ff, "%s", ligne);
		printf("%s", ligne);
	}
	Menu_g();
}
void commande() {//passer les commande
	FILE* fc;
	fc = fopen("commande.txt", "a");
	char commande[20];
	printf("Veuillez introduire votre commande: ");
	scanf("%s", commande);
	fprintf(fc, "%s", commande);
	fclose(fc);
	Menu_g();
}
