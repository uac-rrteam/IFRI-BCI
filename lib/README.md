# Bibliothèque de symboles du projet

Symboles qui ne font pas partie des bibliothèques standard de KiCad 10. Ils sont déclarés dans `../sym-lib-table` avec un chemin relatif (`${KIPRJMOD}/lib/...`), si bien que le projet s'ouvre de la même façon sur tous les postes.

| Fichier | Surnom dans `sym-lib-table` | Symbole | Utilisé par |
| :--- | :--- | :--- | :--- |
| `ADS1299IPAG_IFRI-BCI.kicad_sym` | `ADS1299IPAG_IFRI-BCI` (et alias `ADS1299IPAG`) | `ADS1299IPAG`, 5 unités | feuilles `entree`, `ads1299` |
| `TPD4E1B06DCKR.kicad_sym` | `TPD4E1B06DCKR` | `TPD4E1B06DCKR` | feuille `entree` |

Origine : extraits le 20/10/2026 des copies embarquées dans `entree.kicad_sch` (version du dépôt). Propriétaire : Péniel, qui les remplace par ses versions de référence quand elle pousse ses feuilles.

Toutes les empreintes utilisées viennent des bibliothèques standard de KiCad 10 : il n'y a pas de bibliothèque d'empreintes propre au projet. Le script `utils/commons/scripts/verifier_bibliotheques.cmd` vérifie la lecture de ces fichiers et la présence de chaque empreinte.

Règle : tout nouveau symbole ou empreinte non standard est ajouté ici et déclaré dans `sym-lib-table` (ou `fp-lib-table`) avec `${KIPRJMOD}`, jamais avec un chemin absolu.
