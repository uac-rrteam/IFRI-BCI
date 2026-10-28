# Firmware IFRI-BCI

Ce dossier accueillera le firmware de l'ESP32-S3. Il ne contient pour l'instant que la **définition matérielle de la carte** et le cahier des charges du firmware tiré du schéma. Le choix du framework (ESP-IDF ou Arduino-ESP32) reste ouvert ; `include/ifri_bci_board.h` est utilisable avec les deux.

## Règle de cohérence

`include/ifri_bci_board.h` est la traduction du schéma `esp32.kicad_sch`. Toute modification du schéma qui déplace une broche ou change un pont diviseur se reporte dans ce fichier **dans le même commit**.

## Séquence de démarrage obligatoire

1. Lire `BOARD_PIN_VBUS_DET`. À 1 (USB présent) : pas d'acquisition EEG, signaler l'état par la LED, autoriser seulement la mise à jour et le transfert de fichiers.
2. Lire `VBAT_SENSE`. Sous `BOARD_VBAT_SHUTDOWN_MV` : sommeil profond.
3. ADS1299 : `PWDN` et `RESET` à 1, attendre `BOARD_ADS_POR_WAIT_MS` (2^18 périodes d'horloge, 129 ms), impulsion basse sur `RESET`, envoyer `SDATAC`, vérifier le registre `ID` (0x3E), puis écrire la configuration.
4. Configurer le courant de détection d'électrode (`LOFF.ILEAD_OFF`) à 6 nA ou 24 nA au plus. Les valeurs 6 µA et 24 µA sont interdites (voir `utils/commons/securite_patient.md`).
5. `START` à 1, `RDATAC`, interruption sur front descendant de `DRDY`.

## Format des données

Une trame = 3 octets de statut + 8 × 3 octets = 27 octets. Le statut commence par `1100`, suivi des bits de détection d'électrode puis des bits `GPIO[4:1]` ; le bit `GPIO1` porte le déclencheur externe, synchrone de l'échantillon.

| Fréquence | Débit | Stockage d'une heure |
| :--- | ---: | ---: |
| 250 SPS | 6,75 ko/s | 24 Mo |
| 1 kSPS | 27 ko/s | 97 Mo |

## Règles de consommation

- LED d'état bicolore (`BOARD_PIN_LED_RED`, `BOARD_PIN_LED_GREEN`), actives à l'état haut.
- AVDD activé par `BOARD_PIN_AVDD_EN` seulement après la montée de AVSS (voir `ifri_bci_board.h`).
- Sur USB : puissance d'émission Wi-Fi limitée à `BOARD_WIFI_MAX_TX_DBM_ON_USB` (budget de 500 mA du port).
- Éviter de cumuler émission Wi-Fi à pleine puissance, écriture SD et LED au maximum.

## Points à figer après les essais sur prototype

| Constante | Essai |
| :--- | :--- |
| `BOARD_SD_DET_PRESENT_LEVEL` | insérer et retirer une carte, lire `IO21` |
| étalonnage de `VBAT_SENSE` | comparer à un multimètre de 3,3 à 4,2 V |
| `BOARD_ADS_SPI_HZ_DEFAULT` | augmenter jusqu'à la première erreur de lecture du registre `ID`, puis garder une marge de 2 |

Références : `utils/livingstone/esp32/conception_esp32.md` (§ 4 affectation des broches, § 9 notes firmware) ; ADS1299 SBAS499C.
