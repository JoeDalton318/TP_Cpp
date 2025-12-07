/**
 * @file main.cpp
 * @brief Gestionnaire de budget personnel avec sauvegarde CSV
 * @author JoeDalton318
 * @date 2025
 * 
 * Programme de gestion de dépenses personnelles permettant :
 * - L'ajout de transactions avec date, description, montant et catégorie
 * - L'affichage formaté des dépenses
 * - La suppression de transactions
 * - La sauvegarde/chargement persistant au format CSV
 */

#include <iostream>
#include <vector>
#include <string>
#include <fstream> // Pour la gestion des fichiers
#include <iomanip> // Pour l'alignement du texte (std::setw, std::setprecision)
#include <sstream> // Pour manipuler les chaînes de caractères (String Stream)
#include <ctime>   // Pour récupérer la date du jour

/**
 * @brief Obtient la date actuelle au format ISO 8601 (AAAA-MM-JJ)
 * @return std::string Date formatée AAAA-MM-JJ
 */
std::string getCurrentDate()
{
    std::time_t t = std::time(nullptr);
    std::tm *now = std::localtime(&t);

    char buffer[128];
    // Format : %Y = Année, %m = Mois, %d = Jour
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", now);
    return std::string(buffer);
}

/**
 * @class Transaction
 * @brief Représente une transaction financière (dépense)
 * 
 * Cette classe encapsule les informations d'une dépense :
 * date, description, montant et catégorie
 */
class Transaction
{
private:
    std::string date;        // Date au format AAAA-MM-JJ (ISO 8601)
    std::string description; // Description de la dépense
    double amount;           // Montant en euros
    std::string category;    // Catégorie (Nourriture, Loyer, Loisir, etc.)

public:
    /**
     * @brief Constructeur de Transaction
     * @param d Date au format AAAA-MM-JJ
     * @param desc Description de la transaction
     * @param amt Montant de la transaction
     * @param cat Catégorie de la transaction
     */
    Transaction(std::string d, std::string desc, double amt, std::string cat)
        : date(d), description(desc), amount(amt), category(cat) {}

    // Accesseurs (getters)
    std::string getDate() const { return date; }
    double getAmount() const { return amount; }
    std::string getDescription() const { return description; }
    std::string getCategory() const { return category; }
};

/**
 * @class BudgetManager
 * @brief Gestionnaire principal du budget
 * 
 * Gère la collection de transactions et fournit les opérations CRUD :
 * - Ajout de transactions
 * - Affichage formaté
 * - Suppression
 * - Sauvegarde/Chargement depuis fichier CSV
 */
class BudgetManager
{
private:
    std::vector<Transaction> transactions; // Collection dynamique de transactions

public:
    /**
     * @brief Constructeur - Charge automatiquement les données du fichier CSV
     */
    BudgetManager()
    {
        loadFromFile();
    }

    /**
     * @brief Ajoute une nouvelle transaction
     * 
     * Demande à l'utilisateur les informations de la transaction.
     * Si aucune date n'est saisie, utilise automatiquement la date du jour.
     */
    void addTransaction()
    {
        std::string dateInput, desc, cat;
        double amt;

        std::cout << "Date (AAAA-MM-JJ) ou tapez Entree pour aujourd'hui : ";
        std::cin.ignore(); // Nettoie le buffer d'entrée
        std::getline(std::cin, dateInput);

        // Si l'utilisateur tape juste Entrée (chaîne vide), utilise la date du jour
        if (dateInput.empty())
        {
            dateInput = getCurrentDate();
            std::cout << "-> Date choisie : " << dateInput << "\n";
        }

        std::cout << "Description : ";
        std::getline(std::cin, desc);

        std::cout << "Montant : ";
        std::cin >> amt;

        std::cout << "Categorie : ";
        std::cin >> cat;

        // Crée et ajoute la nouvelle transaction
        Transaction newTrans(dateInput, desc, amt, cat);
        transactions.push_back(newTrans);
        std::cout << "--> Transaction ajoutee !\n";
    }

    /**
     * @brief Affiche toutes les transactions dans un tableau formaté
     * 
     * Présente les données avec colonnes alignées (ID, Date, Description, 
     * Catégorie, Montant) et calcule le total des dépenses.
     */
    void viewTransactions() const
    {
        std::cout << "\n--- LISTE DES DEPENSES ---\n";

        // En-tête du tableau
        std::cout << std::left << std::setw(5) << "ID"
                  << std::setw(12) << "Date"
                  << std::setw(20) << "Description"
                  << std::setw(15) << "Categorie"
                  << std::right << std::setw(10) << "Montant" << "\n";

        std::cout << std::string(62, '-') << "\n";
        
        double total = 0;
        int id = 1;
        std::cout << std::fixed << std::setprecision(2); // Force 2 décimales
        
        for (const auto &t : transactions)
        {
            std::cout << std::left << std::setw(5) << id
                      << std::setw(12) << t.getDate()
                      << std::setw(20) << t.getDescription()
                      << std::setw(15) << t.getCategory()
                      << std::right << std::setw(10) << t.getAmount() << " EUR\n";
            total += t.getAmount();
            id++;
        }
        
        std::cout << "--------------------------------------------------------------\n";
        std::cout << "TOTAL DES DEPENSES : " << std::setw(41) << total << " EUR\n\n";
    }

    /**
     * @brief Sauvegarde toutes les transactions dans un fichier CSV
     * 
     * Format CSV : Date,Description,Montant,Categorie
     * Le fichier est écrasé à chaque sauvegarde.
     */
    void saveToFile()
    {
        std::ofstream myFile("budget.csv");
        
        if (myFile.is_open())
        {
            // Écriture de chaque transaction au format CSV
            for (const auto &t : transactions)
            {
                myFile << t.getDate() << ","
                       << t.getDescription() << ","
                       << t.getAmount() << ","
                       << t.getCategory() << "\n";
            }
            
            myFile.close();
            std::cout << "--> Sauvegarde reussie !\n";
        }
        else
        {
            std::cout << "Erreur de sauvegarde.\n";
        }
    }

    /**
     * @brief Charge les transactions depuis le fichier CSV
     * 
     * Lit le fichier budget.csv et reconstruit les objets Transaction.
     * Les lignes corrompues sont ignorées sans faire planter le programme.
     * Appelé automatiquement au démarrage par le constructeur.
     */
    void loadFromFile()
    {
        std::ifstream myFile("budget.csv");
        
        if (myFile.is_open())
        {
            std::string line;
            
            while (std::getline(myFile, line))
            {
                if (line.empty())
                    continue;

                std::stringstream ss(line);
                std::string date, desc, amtStr, cat;

                // Découpage CSV : Date,Description,Montant,Categorie
                std::getline(ss, date, ',');
                std::getline(ss, desc, ',');
                std::getline(ss, amtStr, ',');
                std::getline(ss, cat, ',');

                try
                {
                    double amt = std::stod(amtStr); // Conversion string -> double
                    transactions.emplace_back(date, desc, amt, cat);
                }
                catch (...)
                {
                    // Ligne corrompue, on ignore
                    continue;
                }
            }
            
            myFile.close();
        }
    }

    /**
     * @brief Supprime une transaction par son ID
     * 
     * Affiche la liste des transactions, demande l'ID à supprimer,
     * puis sauvegarde automatiquement après suppression.
     */
    void deleteTransaction()
    {
        viewTransactions();
        
        if (transactions.empty())
        {
            std::cout << "Rien a supprimer.\n";
            return;
        }

        int idToDelete;
        std::cout << "Entrez l'ID de la ligne a supprimer (0 pour annuler) : ";
        std::cin >> idToDelete;

        if (idToDelete == 0)
            return;

        // Conversion ID utilisateur (1-indexé) -> index vecteur (0-indexé)
        int index = idToDelete - 1;

        // Vérification que l'index est dans les limites du vecteur
        if (index >= 0 && index < static_cast<int>(transactions.size()))
        {
            transactions.erase(transactions.begin() + index);
            std::cout << "--> Transaction " << idToDelete << " supprimee avec succes !\n";
            
            // Sauvegarde automatique pour persister la modification
            saveToFile();
        }
        else
        {
            std::cout << "Erreur : ID invalide.\n";
        }
    }
};

/**
 * @brief Point d'entrée du programme
 * 
 * Affiche un menu interactif permettant de gérer les dépenses.
 */
int main()
{
    BudgetManager manager;
    int choice;

    do
    {
        std::cout << "1. Ajouter une depense\n";
        std::cout << "2. Voir le total et la liste\n";
        std::cout << "3. Supprimer une depense\n";
        std::cout << "4. Sauvegarder\n";
        std::cout << "0. Quitter\n";
        std::cout << "Votre choix : ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            manager.addTransaction();
            break;
        case 2:
            manager.viewTransactions();
            break;
        case 3:
            manager.deleteTransaction();
            break;
        case 4:
            manager.saveToFile();
            break;
        case 0:
            std::cout << "Au revoir !\n";
            break;
        default:
            std::cout << "Choix invalide.\n";
        }
    } while (choice != 0);

    return 0;
}