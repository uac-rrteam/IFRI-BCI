/*
 * ifri_bci_board.h
 * Definition materielle de la carte IFRI-BCI (ADS1299 + ESP32-S3-WROOM-1-N16R8).
 *
 * Source de verite : esp32.kicad_sch v3.1 et alim.kicad_sch v11.4 (28/10/2026).
 * Toute modification du schema qui touche une broche doit etre reportee ici
 * dans le meme commit. Voir firmware/README.md.
 *
 * En-tete independant du framework : utilisable avec ESP-IDF (gpio_num_t)
 * ou Arduino-ESP32 (numeros de broche entiers).
 */
#ifndef IFRI_BCI_BOARD_H
#define IFRI_BCI_BOARD_H

/* ---------------------------------------------------------------------------
 * Bus SPI vers l'ADS1299 (FSPI par IO_MUX : ne pas changer ces broches
 * sans repasser par la matrice GPIO, qui limite la frequence).
 * Mode SPI 1 (CPOL = 0, CPHA = 1). SCLK max ADS1299 : 20 MHz.
 * ------------------------------------------------------------------------- */
#define BOARD_ADS_SPI_HOST_IS_FSPI   1
#define BOARD_PIN_ADS_CS            10   /* ADS_CS,    actif bas            */
#define BOARD_PIN_ADS_MOSI          11   /* ADS_DIN,   R404 33 ohms serie   */
#define BOARD_PIN_ADS_SCLK          12   /* ADS_SCLK,  R403 33 ohms serie   */
#define BOARD_PIN_ADS_MISO          13   /* ADS_DOUT                        */
#define BOARD_PIN_ADS_DRDY          14   /* ADS_DRDY,  actif bas, IT front descendant */
#define BOARD_PIN_ADS_PWDN          15   /* ADS_PWDN,  actif bas            */
#define BOARD_PIN_ADS_RESET         16   /* ADS_RESET, actif bas            */
#define BOARD_PIN_ADS_START         17   /* START, seule source autorisee   */
#define BOARD_ADS_SPI_MODE           1
#define BOARD_ADS_SPI_HZ_DEFAULT     4000000   /* valeur de depart prudente */
#define BOARD_ADS_SPI_HZ_MAX        20000000
#define BOARD_ADS_ID_EXPECTED        0x3E      /* registre ID, ADS1299 8 voies */
#define BOARD_ADS_FCLK_HZ            2048000   /* oscillateur interne (CLKSEL a DVDD) */
/* Attente apres stabilisation des rails avant RESET : 2^18 periodes d'horloge */
#define BOARD_ADS_POR_WAIT_MS        ((1000UL * 262144UL) / BOARD_ADS_FCLK_HZ + 1)  /* = 129 ms */

/* ---------------------------------------------------------------------------
 * Declencheur externe isole (J402 -> TLP2310 -> Trigger_IN)
 * Niveau haut = declencheur actif (optocoupleur non inverseur).
 * Le meme signal arrive sur GPIO1 de l'ADS1299 : le bit GPIO1 du mot de
 * statut est la reference temporelle a l'echantillon pres.
 * ------------------------------------------------------------------------- */
#define BOARD_PIN_TRIGGER_IN         6
#define BOARD_TRIGGER_ACTIVE_LEVEL   1
#define BOARD_ADS_TRIGGER_GPIO       1    /* GPIO1 de l'ADS1299 */

/* ---------------------------------------------------------------------------
 * microSD (SDMMC, mode 1 bit). DAT1 et DAT2 non relies a l'ESP32.
 * ------------------------------------------------------------------------- */
#define BOARD_PIN_SD_CLK            39   /* R408 33 ohms serie */
#define BOARD_PIN_SD_CMD            40
#define BOARD_PIN_SD_D0             41
#define BOARD_PIN_SD_D3             38   /* aussi CS en mode SPI de secours */
#define BOARD_PIN_SD_DET            21   /* tirage 100 k vers +3V3_SD */
#define BOARD_SD_BUS_WIDTH           1
/* Polarite non encore mesuree (contact Hirose DM3D) : a figer apres essai. */
#define BOARD_SD_DET_PRESENT_LEVEL  -1   /* -1 = inconnu, 0 ou 1 apres mesure */

/* ---------------------------------------------------------------------------
 * Surveillance alimentation
 * ------------------------------------------------------------------------- */
#define BOARD_PIN_VBAT_SENSE         1   /* ADC1_CH0, attenuation 12 dB */
#define BOARD_VBAT_DIVIDER_NUM       2   /* VBAT = Vadc * 2 (R406 = R407 = 100 k 1 %) */
#define BOARD_VBAT_DIVIDER_DEN       1
#define BOARD_VBAT_ALERT_MV       3600   /* alerte : sous ~3,55 V le 3V3 n'est plus garanti aux cretes radio (AP2112 DS39724, chute max) */
#define BOARD_VBAT_SHUTDOWN_MV    3400   /* passage en sommeil profond */
#define BOARD_VBAT_FULL_MV        4200
/* VBAT est mesure apres l'interrupteur Q103 : 0 V interrupteur ouvert. */

#define BOARD_PIN_VBUS_DET          42   /* 1 = USB branche : acquisition EEG interdite */

/* Rail analogique positif : EN+ du LM27762 pilote par IO2 (R424 10 k, R425 100 k vers GNDA).
 * AVSS (EN- sur V_SYS) s'etablit des la mise sous tension ; le firmware n'active AVDD qu'ensuite,
 * pour que AVSS - DGND ne depasse jamais +0,2 V (SBAS499C, valeurs maximales). Sequence :
 * lignes ADS basses -> attendre >= 10 ms apres le demarrage -> IO2 = 1 -> attendre tPOR -> RESET. */
#define BOARD_PIN_AVDD_EN           2   /* 1 = AVDD actif ; IO2 sans tirage interne au reset (datasheet v2.2, tab. 2-1) */
#define BOARD_AVDD_EN_DELAY_MS     10   /* marge apres demarrage : temps de montee de AVSS a mesurer */
#define BOARD_VBUS_PRESENT_LEVEL     1

/* ---------------------------------------------------------------------------
 * Interface utilisateur et mise au point
 * ------------------------------------------------------------------------- */
#define BOARD_PIN_LED_RED           48   /* D402 LTST-C195KGJRKT, rouge, R409 1 k, actif haut */
#define BOARD_PIN_LED_GREEN         47   /* D402, vert, R423 1 k, actif haut (orange = les deux) */
#define BOARD_PIN_BOOT               0   /* bouton SW402 */
#define BOARD_PIN_I2C_SDA            8   /* J403, tirage 4,7 k */
#define BOARD_PIN_I2C_SCL            9
#define BOARD_PIN_UART0_TX          43   /* J404, R420 499 ohms */
#define BOARD_PIN_UART0_RX          44
#define BOARD_PIN_USB_DM            19   /* USB natif */
#define BOARD_PIN_USB_DP            20

/* ---------------------------------------------------------------------------
 * Broches a ne jamais utiliser sur cette carte
 * IO35, IO36, IO37 : PSRAM octale du module N16R8.
 * IO3, IO45, IO46  : broches de configuration au demarrage, non cablees.
 * Libres pour extension : IO4, IO5, IO7, IO18.
 * ------------------------------------------------------------------------- */
#define BOARD_PINS_RESERVED    { 3, 35, 36, 37, 45, 46 }
#define BOARD_PINS_FREE        { 4, 5, 7, 18 }

/* ---------------------------------------------------------------------------
 * Regles d'usage issues du schema (voir conception_alim.md et
 * conception_esp32.md)
 * ------------------------------------------------------------------------- */
#define BOARD_RULE_NO_ACQ_ON_USB          1  /* exigence EX-4 */
#define BOARD_WIFI_MAX_TX_DBM_ON_USB     17  /* budget 500 mA sur VBUS */
#define BOARD_ADS_LEADOFF_CURRENT_MAX_NA 24  /* securite patient, voir securite_patient.md */

#endif /* IFRI_BCI_BOARD_H */
