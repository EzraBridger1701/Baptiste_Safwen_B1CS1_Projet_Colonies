# Colonies

> Projet de synthèse - SDD Avancées - XTI102

Toutes les informations sur le projet se trouvent sur la [page du cours](https://cs-efrei.github.io/xti102-sdda/content/projet/fiche-projet.html).

## Démarrage rapide

```bash
./setup.sh           # Vérifie les outils (une seule fois)
./sync.sh            # Récupère le travail de votre binôme
./test-compile.sh    # Compile et lance src/main.c
./save.sh            # Sauvegarde votre travail sur GitHub
./test-local.sh N    # Lance les tests des parties 1 à N et écrit output/rapport.md
./submit.sh N        # Soumet la partie N
```

## Organisation

| Dossier | Contenu |
|---------|---------|
| `src/`, `headers/` | Votre code et le code fourni |
| `patterns/` | Motifs à charger avec `grid_load` |
| `tests/` | Tests de chaque partie |
| `output/` | Fichiers produits par votre programme, dont `replay.txt`, à ouvrir sur la page « Visualiser une simulation » du site |

Le fichier `src/main.c` vous appartient : utilisez-le pour essayer vos fonctions, il n'est pas utilisé par les tests.

## Parties suivantes

Chaque semaine, une **Pull Request** ajoute la nouvelle partie à votre dépôt. Fusionnez-la sur GitHub, puis lancez `./sync.sh`. Une partie n'est comptabilisée que si toutes les précédentes sont validées.

## Windows

Valgrind et AddressSanitizer ne sont pas disponibles sous Windows : `./test-local.sh` y lance les tests sans vérifier la mémoire. La vérification est faite lors de la soumission. Pensez à libérer toute la mémoire allouée.
