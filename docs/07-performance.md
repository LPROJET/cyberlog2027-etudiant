# 07 - Performance (bonus US-09)

Exigence EX-08 : 100 000 lignes en moins de 2 s en **Release**.

1. **Prédiction** (avant de mesurer) : la version simple est de complexité ... ; si n double, le temps est multiplié par ...
2. **Mesures** : `generateur 20000 g.log`, puis `banc_essai g.log`. 3 mesures, médiane.
| Lignes | Simple (ms) | Rapide (ms) | Alertes simple / rapide |
|---|---|---|---|
3. **Lecture** : votre prédiction était-elle juste ? Pourquoi garder la version simple ? Pourquoi la version parallèle ne divise-t-elle pas le temps par 4 ?
