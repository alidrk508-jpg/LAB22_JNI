# JNIDemo - Laboratoire JNI (Java Native Interface)

Ce projet démontre l'intégration de code natif C++ dans une application Android en utilisant JNI et CMake. Il comprend diverses tâches de calcul, des benchmarks de performance et des techniques modernes d'enregistrement JNI.

<img src="./demo/demo.gif" width="300" height="500">

## 🚀 Fonctionnalités Clés

- **Hello World Natif** : Échange de chaînes de caractères de base entre C++ et Java.
- **Calcul de Factorielle** : Calcul avec gestion d'erreurs native et détection de dépassement de capacité (overflow).
- **Manipulation de Chaînes** : Inversion de chaînes en C++ et retour vers Java.
- **Traitement de Tableaux** : Somme de tableaux d'entiers de manière native.
- **Extension A - Multiplication Matricielle** : Multiplie des matrices 2x2 en utilisant le code natif.
- **Extension B - Détection d'Erreur Native** : Vérifie la présence de caractères interdits (`@`, `#`) dans les chaînes.
- **Extension C - Benchmark de Performance** : Comparaison en temps réel des durées d'exécution entre Java et C++ pour 100 millions d'itérations.
- **Extension D - Enregistrement Dynamique** : Utilise `RegisterNatives` et `JNI_OnLoad` pour une gestion plus propre des symboles, évitant les conventions de nommage JNI standard.

## 🛠️ Structure du Projet

- `app/src/main/cpp/native-lib.cpp` : Implémentation des fonctions natives avec la signature `drk_`.
- `app/src/main/cpp/CMakeLists.txt` : Configuration de build CMake.
- `app/src/main/java/com/example/jnidemo/MainActivity.java` : Déclarations Java et logique UI.
- `app/src/main/res/layout/activity_main.xml` : Mise en page UI avec des IDs préfixés par `drk_`.

## 📊 Résultats Attendus

Lors de l'exécution de l'application, vous devriez voir :
1. **Hello from C++ via JNI !**
2. **Factoriel de 10 = 3628800**
3. **Texte inverse : !lufrewop si INJ**
4. **Somme du tableau = 150**
5. **Résultats du Benchmark** : Démontrant l'avantage de vitesse du code natif.
6. **Résultats Matrice & Validation** : Sorties des extensions avancées.

## 🔧 Installation & Exécution

1. Ouvrez le projet dans **Android Studio**.
2. Assurez-vous d'avoir installé le **NDK** et **CMake** via le SDK Manager.
3. Synchronisez le projet avec les fichiers Gradle.
4. Lancez l'application sur un émulateur ou un appareil physique.

---
*Développé dans le cadre d'un exercice de laboratoire JNI.*
