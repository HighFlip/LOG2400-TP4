# MiniDesign

Projet TP4 - LOG2400

## Compilation

Pour compiler le projet, utilisez la commande suivante à la racine :

```bash
g++ MiniDesign.cpp Modele/*.cpp Vue/*.cpp -o MiniDesign
```

## Exécution

### Lancement manuel

```bash
./MiniDesign "(5,0) (14,16) (23,0) (0,8) (0,0) (28,8)"
```

### Exécution avec scénario de test

Vous pouvez utiliser le fichier `scenario1.txt` pour simuler le premier scénario automatiquement :

```bash
./MiniDesign "(5,0) (14,16) (23,0) (0,8) (0,0) (28,8)" < scenario1.txt
```
