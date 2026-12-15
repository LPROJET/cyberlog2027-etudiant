# 02 - Analyse du besoin (à compléter par le groupe)

Voir `01-cahier-des-charges.md` (le besoin du client). Ce document est **le vôtre** : il montre que vous avez compris le besoin.

## 1. Acteurs et cas d'utilisation
Qui utilise le système, et pour quoi faire ? (complétez `diagrammes/uml-cas-utilisation-a-completer.png` ensemble en S1)

## 2. Scénario « Analyser un fichier de logs »
Préconditions, scénario nominal en étapes numérotées, variantes (fichier introuvable, fichier vide, options).

## 3. Scénario « Envoyer des lignes par le réseau »
Mêmes rubriques.

## 4. Questions sur l'extrait de journal (S1)
Répondez aux 5 questions posées en séance. Justifiez chaque réponse par une ligne du journal.
1. Combien de lignes valides, combien invalides ?
2. Quelle IP a un comportement suspect, et pourquoi ?
3. Que vaut `1767236400 % 86400` ? Quelle heure UTC est-ce ?
4. Que signifie une connexion réussie juste après des échecs ?
5. Pourquoi faut-il un seuil et une fenêtre, et comment les choisir ?

## 5. Exigences et traçabilité
Complétez `diagrammes/sysml-exigences-a-completer.png` : chaque exigence, son critère mesurable, le cas de recette.

## 6. Questions d'analyse
Qu'est-ce qu'une alerte « utile » ? Un faux positif coûte quoi ? Que perd-on si le serveur n'authentifie pas ses clients ?
