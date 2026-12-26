#!/usr/bin/env python3
# Genera Languages/<idioma> (Latin-1) a partir de esta tabla. Formato: una linea en ingles y debajo su traduccion.
import os,sys
L=[('español','Español'),('deutsch','Deutsch'),('italiano','Italiano'),('français','Français')]
T='''
Latest|Nuevas|Neu|Nuove|Récent
Search|Buscar|Suche|Cerca|Cherche
Saved|Guardadas|Gespeichert|Salvate|Enregistrées
Stopping...|Parando...|Wird gestoppt...|Arresto...|Arrêt...
Playlist|Lista|Liste|Lista|Liste
All|Todas|Alle|Tutte|Tout
Auto|Auto|Auto|Auto|Auto
Native|Nativo|Nativ|Nativo|Natif
Emulation|Emulación|Emulation|Emulazione|Émulation
Types|Tipos|Typen|Tipi|Types
Demos|Demos|Demos|Demo|Démos
Intros|Intros|Intros|Intro|Intros
Others|Otras|Andere|Altre|Autres
Download|Descargar|Laden|Scarica|Télécharger
Downloaded|Descargada|Geladen|Scaricata|Téléchargé
Cancel|Cancelar|Abbrechen|Annulla|Annuler
Open drawer|Abrir cajón|Schublade|Apri cassetto|Ouvrir tiroir
Play all|Ver todas|Alle|Tutte|Tout voir
Stop|Parar|Stopp|Ferma|Arrêter
Shuffle|Mezclar|Zufall|Mescola|Mélanger
No limit|Sin límite|Ohne Limit|No limite|Sans limite
Recent|Recientes|Neueste|Recenti|Récentes
Year|Año|Jahr|Anno|Année
Sorted by: |Orden: |Sortiert nach: |Ordine: |Tri : 
Clear|Vaciar|Leeren|Svuota|Vider
Add all|Añadir|Hinzu|Aggiungi|Ajouter
Save|Guardar|Sichern|Salva|Sauver
Open|Abrir|Öffnen|Apri|Ouvrir
OK|Vale|OK|OK|OK
Delete?|¿Borrar?|Löschen?|Eliminare?|Effacer ?
Name: |Nombre: |Name: |Nome: |Nom : 
Not saved|Sin guardar|Nicht gesichert|Non salvata|Non sauvée
Find a demo...|Busca una demo...|Demo suchen...|Cerca una demo...|Chercher une démo...
Pick a demo from the list|Elige una demo de la lista|Wähle eine Demo aus der Liste|Scegli una demo dalla lista|Choisissez une démo dans la liste
No screenshot|Sin imagen|Kein Bild|Nessuna immagine|Pas d'image
Loading...|Cargando...|Lade...|Carico...|Chargement...
by |de |von |di |par 
 by | de | von | di | par 
 BY | DE | VON | DI | PAR 
 up   | a favor   | gut   | su   | pour   
 so-so   | regular   | mittel   | così così   | bof   
 down| en contra| schlecht| giù| contre
No credits on Pouet for this production|Pouet no tiene créditos de esta producción|Keine Credits auf Pouet für diese Produktion|Nessun credito su Pouet per questa produzione|Pas de crédits sur Pouet pour cette production
No saved playlists yet|Aún no hay listas guardadas|Noch keine Listen gesichert|Nessuna lista salvata|Aucune liste sauvée
Asking Pouet...|Preguntando a Pouet...|Frage Pouet...|Chiedo a Pouet...|Requête à Pouet...
Nothing with this filter|Nada con este filtro|Nichts mit diesem Filter|Niente con questo filtro|Rien avec ce filtre
Press + on a demo to add it here|Pulsa + en una demo para añadirla|Mit + kommt eine Demo hierher|Premi + su una demo per aggiungerla|Cliquez + pour ajouter une démo ici
Click a star to keep a demo here|Pulsa una estrella para guardarla aquí|Mit dem Stern kommt sie hierher|Clicca una stella per tenerla qui|Cliquez une étoile pour la garder ici
Nothing downloaded yet|Aún no has descargado nada|Noch nichts geladen|Ancora niente di scaricato|Rien de téléchargé
Type a name and press Return|Escribe un nombre y pulsa Intro|Namen eingeben und Return drücken|Scrivi un nome e premi Invio|Tapez un nom puis Entrée
No connection|Sin conexión|Keine Verbindung|Nessuna connessione|Pas de connexion
Nothing here|Aquí no hay nada|Hier ist nichts|Qui non c'è niente|Rien ici
NOW PLAYING: |EN MARCHA: |LÄUFT: |IN ONDA: |EN COURS : 
PLAYING: |VIENDO: |LÄUFT: |IN ONDA: |LECTURE : 
UNPACKING |DESCOMPRIMIENDO |ENTPACKE |DECOMPRIMO |DÉCOMPRESSION 
LOADING |CARGANDO |LADE |CARICO |CHARGEMENT 
NEXT DEMO IN |SIGUIENTE EN |NÄCHSTE DEMO IN |PROSSIMA TRA |SUIVANTE DANS 
READY: |LISTA: |BEREIT: |PRONTA: |PRÊT : 
READY (NATIVE): |LISTA (NATIVO): |BEREIT (NATIV): |PRONTA (NATIVO): |PRÊT (NATIF) : 
DEMOSCOUT - PICK A DEMO|DEMOSCOUT - ELIGE UNA DEMO|DEMOSCOUT - WÄHLE EINE DEMO|DEMOSCOUT - SCEGLI UNA DEMO|DEMOSCOUT - CHOISISSEZ UNE DÉMO
Fresh on the Amiga:   |Recién salidas en Amiga:   |Neu auf dem Amiga:   |Novità su Amiga:   |Nouveau sur Amiga :   
Welcome to DemoScout|Te damos la bienvenida a DemoScout|Willkommen bei DemoScout|Benvenuto in DemoScout|Bienvenue dans DemoScout
Downloading...|Descargando...|Lade herunter...|Scarico...|Téléchargement...
Searching...|Buscando...|Suche...|Cerco...|Recherche...
Getting the latest Amiga demos...|Buscando las últimas demos de Amiga...|Hole die neuesten Amiga-Demos...|Cerco le ultime demo per Amiga...|Recherche des dernières démos Amiga...
Cancelling...|Cancelando...|Breche ab...|Annullo...|Annulation...
 latest Amiga productions from Pouet| producciones recientes de Amiga en Pouet| neueste Amiga-Produktionen auf Pouet| ultime produzioni Amiga su Pouet| dernières productions Amiga sur Pouet
 Amiga productions found| producciones de Amiga encontradas| Amiga-Produktionen gefunden| produzioni Amiga trovate| productions Amiga trouvées
Saved in |Guardada en |Gesichert in |Salvata in |Sauvée dans 
Running |Ejecutando |Starte |Eseguo |Lancement de 
The demo has finished|La demo ha terminado|Die Demo ist zu Ende|La demo è finita|La démo est terminée
A demo is already running|Ya hay una demo en marcha|Es läuft schon eine Demo|C'è già una demo in esecuzione|Une démo tourne déjà
A demo is still running: end it before closing DemoScout|Aún hay una demo en marcha: termínala antes de cerrar DemoScout|Es läuft noch eine Demo: beende sie, bevor du DemoScout schließt|Una demo è ancora in esecuzione: chiudila prima di uscire|Une démo tourne encore : terminez-la avant de quitter
End the demo on screen first|Termina antes la demo que está en pantalla|Beende zuerst die laufende Demo|Chiudi prima la demo sullo schermo|Terminez d'abord la démo à l'écran
Could not start the demo|No se ha podido arrancar la demo|Die Demo konnte nicht gestartet werden|Impossibile avviare la demo|Impossible de lancer la démo
The demo is not there any more|La demo ya no está en su sitio|Die Demo ist nicht mehr da|La demo non c'è più|La démo n'est plus là
The drawer is not there any more|El cajón ya no está en su sitio|Die Schublade ist nicht mehr da|Il cassetto non c'è più|Le tiroir n'est plus là
This production has no download link|Esta producción no tiene enlace de descarga|Diese Produktion hat keinen Download-Link|Questa produzione non ha un link per scaricarla|Cette production n'a pas de lien de téléchargement
Added to the playlist|Añadida a la lista|Zur Liste hinzugefügt|Aggiunta alla lista|Ajoutée à la liste
All added to the playlist|Todas añadidas a la lista|Alle zur Liste hinzugefügt|Tutte aggiunte alla lista|Toutes ajoutées à la liste
: out of the playlist|: fuera de la lista|: aus der Liste entfernt|: tolta dalla lista|: retirée de la liste
: in your favorites|: en tus favoritas|: in deinen Favoriten|: nei tuoi preferiti|: dans vos favoris
: out of your favorites|: fuera de tus favoritas|: aus den Favoriten entfernt|: tolta dai preferiti|: retirée de vos favoris
Playlist started|Lista en marcha|Liste gestartet|Lista avviata|Liste lancée
Playlist stopped|Lista parada|Liste gestoppt|Lista fermata|Liste arrêtée
Playlist stopped. The demo on screen has to be ended by hand|Lista parada. La demo en pantalla hay que terminarla a mano|Liste gestoppt. Die laufende Demo musst du selbst beenden|Lista fermata. La demo sullo schermo va chiusa a mano|Liste arrêtée. La démo à l'écran doit être terminée à la main
Playlist cleared|Lista vacía|Liste geleert|Lista svuotata|Liste vidée
Playlist deleted|Lista borrada|Liste gelöscht|Lista eliminata|Liste effacée
Playlist saved: |Lista guardada: |Liste gesichert: |Lista salvata: |Liste sauvée : 
Playlist opened: |Lista abierta: |Liste geöffnet: |Lista aperta: |Liste ouverte : 
The playlist could not be saved|No se ha podido guardar la lista|Die Liste konnte nicht gesichert werden|Impossibile salvare la lista|Impossible de sauver la liste
Type a name for the playlist and press Return|Escribe un nombre para la lista y pulsa Intro|Namen für die Liste eingeben und Return drücken|Scrivi un nome per la lista e premi Invio|Tapez un nom pour la liste puis Entrée
That name is already used. Press Return again to replace it|Ese nombre ya existe. Pulsa Intro otra vez para reemplazarla|Der Name ist schon vergeben. Nochmal Return zum Ersetzen|Il nome esiste già. Premi ancora Invio per sostituirla|Ce nom existe déjà. Entrée de nouveau pour remplacer
The current list is not saved. Click again to open this one anyway|La lista actual no está guardada. Pulsa otra vez para abrir esta igualmente|Die aktuelle Liste ist nicht gesichert. Nochmal klicken, um diese zu öffnen|La lista attuale non è salvata. Clicca ancora per aprire questa|La liste actuelle n'est pas sauvée. Recliquez pour ouvrir celle-ci
Stop the playlist first|Para antes la lista|Stoppe zuerst die Liste|Ferma prima la lista|Arrêtez d'abord la liste
Time is up: next demo|Se acabó el tiempo: siguiente demo|Zeit ist um: nächste Demo|Tempo scaduto: prossima demo|Temps écoulé : démo suivante
The playlist stopped: none of its demos can be launched here|Lista parada: ninguna de sus demos se puede ejecutar aquí|Liste gestoppt: keine der Demos läuft hier|Lista fermata: nessuna demo può essere avviata qui|Liste arrêtée : aucune de ses démos ne peut tourner ici
Skipped: this demo cannot be launched here|Saltada: esta demo no se puede ejecutar aquí|Übersprungen: diese Demo läuft hier nicht|Saltata: questa demo non può essere avviata qui|Sautée : cette démo ne peut pas tourner ici
Skipped: not in the lists any more|Saltada: ya no está en las listas|Übersprungen: nicht mehr in den Listen|Saltata: non è più nelle liste|Sautée : elle n'est plus dans les listes
Skipped: no download link|Saltada: no tiene enlace de descarga|Übersprungen: kein Download-Link|Saltata: nessun link per scaricarla|Sautée : pas de lien de téléchargement
Skipped: no connection|Saltada: no hay conexión|Übersprungen: keine Verbindung|Saltata: nessuna connessione|Sautée : pas de connexion
Shuffle on|Orden aleatorio activado|Zufall an|Ordine casuale attivo|Ordre aléatoire activé
Shuffle off|Orden aleatorio desactivado|Zufall aus|Ordine casuale spento|Ordre aléatoire désactivé
Scanlines off|Sin scanlines|Scanlines aus|Senza scanline|Sans scanlines
Scanlines: soft|Scanlines: suaves|Scanlines: schwach|Scanline: leggere|Scanlines : douces
Scanlines: strong|Scanlines: fuertes|Scanlines: stark|Scanline: forti|Scanlines : fortes
Playlist: no time limit|Lista: sin límite de tiempo|Liste: ohne Zeitlimit|Lista: senza limite di tempo|Liste : sans limite de temps
Playlist: time limit for the emulated demos|Lista: límite de tiempo para las demos emuladas|Liste: Zeitlimit für emulierte Demos|Lista: limite di tempo per le demo emulate|Liste : limite de temps pour les démos émulées
Auto: old demos and boot disks in the emulator, the rest native|Auto: demos antiguas y discos de arranque en el emulador, el resto en nativo|Auto: alte Demos und Bootdisks im Emulator, der Rest nativ|Auto: demo vecchie e dischi di avvio nell'emulatore, il resto nativo|Auto : vieilles démos et disquettes dans l'émulateur, le reste en natif
Native: demos take over the whole Amiga|Nativo: las demos toman todo el Amiga|Nativ: Demos übernehmen den ganzen Amiga|Nativo: le demo prendono tutto l'Amiga|Natif : les démos prennent tout l'Amiga
Emulation: demos run here, inside the player|Emulación: las demos se ven aquí, dentro del reproductor|Emulation: Demos laufen hier im Player|Emulazione: le demo girano qui, nel lettore|Émulation : les démos tournent ici, dans le lecteur
Click the picture for the left button. Esc: stop, N: next, F: full screen|Clic en la imagen: botón izquierdo. Esc: parar, N: siguiente, F: pantalla completa|Klick ins Bild: linke Taste. Esc: Stopp, N: nächste, F: Vollbild|Clic sull'immagine: tasto sinistro. Esc: ferma, N: prossima, F: schermo intero|Clic sur l'image : bouton gauche. Esc : arrêt, N : suivante, F : plein écran
This demo asks for a faster processor: if it fails here, try Native mode|Esta demo pide un procesador más rápido: si falla aquí, prueba en Nativo|Diese Demo braucht einen schnelleren Prozessor: sonst Nativ versuchen|Questa demo chiede un processore più veloce: se non va, prova in Nativo|Cette démo demande un processeur plus rapide : sinon, essayez en Natif
This demo needs XPK, and it is not installed on this Amiga|Esta demo necesita XPK, y no está instalado en este Amiga|Diese Demo braucht XPK, das auf diesem Amiga fehlt|Questa demo richiede XPK, che non è installato su questo Amiga|Cette démo a besoin d'XPK, qui n'est pas installé sur cet Amiga
Log, to report problems|Registro de fallos|Protokoll für Fehler|Registro dei problemi|Journal des problèmes
On|Sí|Ein|Sì|Oui
XPK, for some old demos|XPK, para demos antiguas|XPK, für alte Demos|XPK, per demo vecchie|XPK, pour vieilles démos
Installed|Instalado|Installiert|Installato|Installé
Install|Instalar|Installieren|Installa|Installer
XPK is already installed|XPK ya está instalado|XPK ist schon installiert|XPK è già installato|XPK est déjà installé
XPK is installed|XPK ya está instalado|XPK ist installiert|XPK è installato|XPK est installé
Downloading XPK...|Descargando XPK...|XPK wird geladen...|Scaricamento di XPK...|Téléchargement de XPK...
LOADING XPK|BAJANDO XPK|LADE XPK|SCARICO XPK|CHARGEMENT XPK
INSTALLING XPK|INSTALANDO XPK|INSTALLIERE XPK|INSTALLO XPK|INSTALLATION XPK
The XPK package is not the expected one: nothing was changed|El paquete de XPK no es el esperado: no se ha cambiado nada|Unerwartetes XPK-Paket: nichts wurde geändert|Il pacchetto XPK non è quello previsto: nessuna modifica|Paquet XPK inattendu : rien n'a été modifié
XPK is a set of free libraries that some old demos use to unpack their files.\\n\\nDownload it from Aminet (about 220 KB) and install it now?|XPK son unas librerías gratuitas que algunas demos antiguas usan para descomprimir sus archivos.\\n\\n¿Lo descargo de Aminet (unos 220 KB) y lo instalo ahora?|XPK sind freie Bibliotheken, mit denen manche alte Demos ihre Dateien entpacken.\\n\\nJetzt aus dem Aminet laden (etwa 220 KB) und installieren?|XPK è un gruppo di librerie gratuite che alcune vecchie demo usano per decomprimere i file.\\n\\nScaricarlo da Aminet (circa 220 KB) e installarlo ora?|XPK est un ensemble de bibliothèques gratuites que d'anciennes démos utilisent pour décompresser leurs fichiers.\\n\\nLe télécharger d'Aminet (environ 220 Ko) et l'installer maintenant ?
This demo needs XPK, a set of free libraries to unpack its files,\\nand it is not installed on this Amiga.\\n\\nDownload it from Aminet (about 220 KB) and install it now?|Esta demo necesita XPK, unas librerías gratuitas para descomprimir sus archivos,\\ny no está instalado en este Amiga.\\n\\n¿Lo descargo de Aminet (unos 220 KB) y lo instalo ahora?|Diese Demo braucht XPK, freie Bibliotheken zum Entpacken ihrer Dateien.\\nAuf diesem Amiga fehlt es.\\n\\nJetzt aus dem Aminet laden (etwa 220 KB) und installieren?|Questa demo richiede XPK, librerie gratuite per decomprimere i suoi file,\\ne non è installato su questo Amiga.\\n\\nScaricarlo da Aminet (circa 220 KB) e installarlo ora?|Cette démo a besoin de XPK, des bibliothèques gratuites pour décompresser ses fichiers,\\net il n'est pas installé sur cet Amiga.\\n\\nLe télécharger d'Aminet (environ 220 Ko) et l'installer maintenant ?
The emulator could not start this demo|El emulador no ha podido arrancar esta demo|Der Emulator konnte diese Demo nicht starten|L'emulatore non ha potuto avviare questa demo|L'émulateur n'a pas pu lancer cette démo
This demo does not fit in the disk of the emulator: try it in Native mode|Esta demo no cabe en el disco del emulador: pruébala en modo Nativo|Diese Demo passt nicht auf die Disk des Emulators: versuche es nativ|Questa demo non entra nel disco dell'emulatore: prova in modo Nativo|Cette démo ne tient pas sur la disquette de l'émulateur : essayez en natif
The path of this demo is too long|La ruta de esta demo es demasiado larga|Der Pfad dieser Demo ist zu lang|Il percorso di questa demo è troppo lungo|Le chemin de cette démo est trop long
Not enough memory for the emulator|No hay memoria suficiente para el emulador|Nicht genug Speicher für den Emulator|Memoria insufficiente per l'emulatore|Pas assez de mémoire pour l'émulateur
DemoUAE, the emulator, is missing from the drawer of DemoScout|Falta DemoUAE, el emulador, en el cajón de DemoScout|DemoUAE, der Emulator, fehlt in der Schublade von DemoScout|DemoUAE, l'emulatore, manca nel cassetto di DemoScout|DemoUAE, l'émulateur, manque dans le tiroir de DemoScout
Opening en.amigatronics.com in your browser|Abriendo en.amigatronics.com en tu navegador|Öffne en.amigatronics.com im Browser|Apro en.amigatronics.com nel browser|Ouverture de en.amigatronics.com dans le navigateur
Our web site: https://en.amigatronics.com  (openurl.library or a browser is missing)|Nuestra web: https://en.amigatronics.com  (falta openurl.library o un navegador)|Unsere Website: https://en.amigatronics.com  (openurl.library oder ein Browser fehlt)|Il nostro sito: https://en.amigatronics.com  (manca openurl.library o un browser)|Notre site : https://en.amigatronics.com  (openurl.library ou navigateur absent)
Preferences|Preferencias|Einstellungen|Preferenze|Préférences
Language|Idioma|Sprache|Lingua|Langue
Run demos in|Ver las demos en|Demos starten|Esegui le demo in|Lancer les démos en
Time per demo in playlists|Tiempo por demo en las listas|Zeit pro Demo in Listen|Tempo per demo nelle liste|Temps par démo dans les listes
Emulated demos|Demos emuladas|Emulierte Demos|Demo emulate|Démos émulées
In the window|En la ventana|Im Fenster|Nella finestra|Dans la fenêtre
Full screen|Pantalla completa|Vollbild|Schermo intero|Plein écran
Emulation: full screen. Esc or F goes back to the window|Emulación: pantalla completa. Esc o F vuelve a la ventana|Emulation: Vollbild. Esc oder F führt zurück ins Fenster|Emulazione: schermo intero. Esc o F torna alla finestra|Émulation : plein écran. Esc ou F revient à la fenêtre
The full screen could not be opened|No se ha podido abrir la pantalla completa|Vollbild konnte nicht geöffnet werden|Impossibile aprire lo schermo intero|Impossible d'ouvrir le plein écran
Scanlines|Scanlines|Scanlines|Scanline|Scanlines
Skin|Skin|Skin|Skin|Skin
Default|Normal|Standard|Normale|Normal
Off|No|Aus|No|Non
Soft|Suaves|Schwach|Leggere|Douces
Strong|Fuertes|Stark|Forti|Fortes
Visit our web site|Visita nuestra web|Unsere Website|Visita il nostro sito|Visitez notre site
The demoscene on your Amiga, one click away.\\nBrowse, download and watch demos without leaving the Workbench.|La demoscene en tu Amiga, a un clic.\\nBusca, descarga y mira demos sin salir del Workbench.|Die Demoszene auf deinem Amiga, nur einen Klick entfernt.\\nDemos suchen, laden und ansehen, ohne die Workbench zu verlassen.|La demoscene sul tuo Amiga, a portata di clic.\\nCerca, scarica e guarda le demo senza uscire dal Workbench.|La demoscene sur votre Amiga, à un clic.\\nCherchez, téléchargez et regardez des démos sans quitter le Workbench.
Demos, pictures and credits: pouet.net and scene.org\\nEmulator based on E-UAE, by Bernd Schmidt, Richard Drummond and others\\nFree software, GNU General Public License|Demos, imágenes y créditos: pouet.net y scene.org\\nEmulador basado en E-UAE, de Bernd Schmidt, Richard Drummond y otros\\nSoftware libre, licencia GNU GPL|Demos, Bilder und Credits: pouet.net und scene.org\\nEmulator basiert auf E-UAE von Bernd Schmidt, Richard Drummond und anderen\\nFreie Software, GNU General Public License|Demo, immagini e crediti: pouet.net e scene.org\\nEmulatore basato su E-UAE, di Bernd Schmidt, Richard Drummond e altri\\nSoftware libero, licenza GNU GPL|Démos, images et crédits : pouet.net et scene.org\\nÉmulateur basé sur E-UAE, de Bernd Schmidt, Richard Drummond et d'autres\\nLogiciel libre, licence GNU GPL
This demo needs WarpOS, and it is not installed on this Amiga.\\nYour PowerPC card is there: install WarpUP and try again.|Esta demo necesita WarpOS y no está instalado en este Amiga.\\nLa tarjeta PowerPC sí está: instala WarpUP y prueba otra vez.|Diese Demo braucht WarpOS, das hier nicht installiert ist.\\nDie PowerPC-Karte ist da: installiere WarpUP und versuche es erneut.|Questa demo richiede WarpOS, che non è installato su questo Amiga.\\nLa scheda PowerPC c'è: installa WarpUP e riprova.|Cette démo a besoin de WarpOS, qui n'est pas installé sur cet Amiga.\\nLa carte PowerPC est là : installez WarpUP et réessayez.
This demo is for PowerPC (WarpOS), and this Amiga has no PowerPC running WarpOS.\\nPiStorm cannot emulate PowerPC yet. WinUAE can, with a PowerPC card set up.|Esta demo es para PowerPC (WarpOS) y este Amiga no tiene PowerPC con WarpOS.\\nPiStorm aún no emula PowerPC. WinUAE sí, con una tarjeta PowerPC configurada.|Diese Demo ist für PowerPC (WarpOS), und dieser Amiga hat keinen PowerPC mit WarpOS.\\nPiStorm kann PowerPC noch nicht emulieren. WinUAE kann es, mit PowerPC-Karte.|Questa demo è per PowerPC (WarpOS) e questo Amiga non ha un PowerPC con WarpOS.\\nPiStorm non emula ancora il PowerPC. WinUAE sì, con una scheda PowerPC configurata.|Cette démo est pour PowerPC (WarpOS), et cet Amiga n'a pas de PowerPC avec WarpOS.\\nPiStorm n'émule pas encore le PowerPC. WinUAE oui, avec une carte PowerPC configurée.
This is a PowerPC program for PowerUP, MorphOS or AmigaOS 4.\\nIt cannot run on this system.|Es un programa PowerPC para PowerUP, MorphOS o AmigaOS 4.\\nNo puede funcionar en este sistema.|Das ist ein PowerPC-Programm für PowerUP, MorphOS oder AmigaOS 4.\\nEs läuft auf diesem System nicht.|È un programma PowerPC per PowerUP, MorphOS o AmigaOS 4.\\nNon può funzionare su questo sistema.|C'est un programme PowerPC pour PowerUP, MorphOS ou AmigaOS 4.\\nIl ne peut pas tourner sur ce système.
This disk will be recorded on the floppy in DF0:, which will be erased,\\nand then the Amiga will restart. Unsaved work will be lost.\\n\\nPut in an 880 KB floppy without write protection.\\nTo come back, take the floppy out and restart.\\n\\nWith a Gotek, choose a writable image, or save the ADF for its USB stick.|Este disco se grabará en el disquete de DF0:, que se borrará,\\ny después el Amiga se reiniciará. Perderás lo que no hayas guardado.\\n\\nPon un disquete de 880 KB sin protección contra escritura.\\nPara volver, saca el disquete y reinicia.\\n\\nCon un Gotek, elige una imagen que se pueda escribir o guarda el ADF para su USB.|Diese Disk wird auf die Diskette in DF0: geschrieben, die dabei gelöscht wird.\\nDanach startet der Amiga neu. Nicht gespeicherte Arbeit geht verloren.\\n\\nLege eine 880-KB-Diskette ohne Schreibschutz ein.\\nZum Zurückkehren die Diskette herausnehmen und neu starten.\\n\\nMit einem Gotek: beschreibbares Image wählen oder das ADF für den USB-Stick speichern.|Questo disco sarà registrato sul floppy in DF0:, che verrà cancellato,\\ne poi l'Amiga si riavvierà. Il lavoro non salvato andrà perso.\\n\\nInserisci un floppy da 880 KB senza protezione da scrittura.\\nPer tornare, togli il floppy e riavvia.\\n\\nCon un Gotek, scegli un'immagine scrivibile o salva l'ADF per la sua chiavetta USB.|Ce disque sera enregistré sur la disquette de DF0:, qui sera effacée,\\npuis l'Amiga redémarrera. Le travail non enregistré sera perdu.\\n\\nMettez une disquette de 880 Ko sans protection en écriture.\\nPour revenir, retirez la disquette et redémarrez.\\n\\nAvec un Gotek, choisissez une image inscriptible ou enregistrez l'ADF pour sa clé USB.
Save ADF|Guardar ADF|ADF speichern|Salva ADF|Enregistrer l'ADF
Saving the ADF...|Guardando el ADF...|ADF wird gespeichert...|Salvataggio dell'ADF...|Enregistrement de l'ADF...
The ADF is in the drawer of the demo|El ADF está en el cajón de la demo|Das ADF liegt in der Schublade der Demo|L'ADF è nel cassetto della demo|L'ADF est dans le tiroir de la démo
The ADF could not be saved: is the disk full?|No se pudo guardar el ADF: ¿está lleno el disco?|Das ADF konnte nicht gespeichert werden: Ist die Platte voll?|Impossibile salvare l'ADF: il disco è pieno?|L'ADF n'a pas pu être enregistré : disque plein ?
The disk of this demo could not be read|No se pudo leer el disco de esta demo|Die Disk dieser Demo konnte nicht gelesen werden|Impossibile leggere il disco di questa demo|Le disque de cette démo n'a pas pu être lu
This disk has a special format: it can only be seen in Emulation|Este disco tiene un formato especial: solo se puede ver en Emulación|Diese Disk hat ein Sonderformat: nur in der Emulation zu sehen|Questo disco ha un formato speciale: si vede solo in Emulazione|Ce disque a un format spécial : visible seulement en Émulation
There is no floppy drive DF0: on this Amiga|Este Amiga no tiene disquetera DF0:|Dieser Amiga hat kein Diskettenlaufwerk DF0:|Questo Amiga non ha il drive DF0:|Cet Amiga n'a pas de lecteur DF0:
There is no floppy in DF0:\\nPut one in and try again.|No hay disquete en DF0:\\nPon uno y prueba otra vez.|In DF0: ist keine Diskette.\\nLege eine ein und versuche es noch einmal.|Non c'è nessun floppy in DF0:\\nInseriscine uno e riprova.|Il n'y a pas de disquette dans DF0:\\nMettez-en une et réessayez.
The floppy in DF0: is write protected.\\nClose its tab and try again.|El disquete de DF0: está protegido contra escritura.\\nCierra su pestaña y prueba otra vez.|Die Diskette in DF0: ist schreibgeschützt.\\nSchließe den Schieber und versuche es noch einmal.|Il floppy in DF0: è protetto da scrittura.\\nChiudi la linguetta e riprova.|La disquette de DF0: est protégée en écriture.\\nFermez le volet et réessayez.
The floppy in DF0: is high density.\\nUse a normal one, of 880 KB.|El disquete de DF0: es de alta densidad.\\nUsa uno normal, de 880 KB.|Die Diskette in DF0: ist eine HD-Diskette.\\nNimm eine normale mit 880 KB.|Il floppy in DF0: è ad alta densità.\\nUsane uno normale, da 880 KB.|La disquette de DF0: est en haute densité.\\nPrenez-en une normale, de 880 Ko.
Cancelled: the floppy is half recorded|Cancelado: el disquete ha quedado a medias|Abgebrochen: die Diskette ist nur halb beschrieben|Annullato: il floppy è registrato a metà|Annulé : la disquette est à moitié enregistrée
The floppy could not be recorded: it seems damaged.\\nTry another one.|No se pudo grabar el disquete: parece dañado.\\nPrueba con otro.|Die Diskette ließ sich nicht beschreiben: sie scheint defekt.\\nVersuche eine andere.|Impossibile registrare il floppy: sembra danneggiato.\\nProvane un altro.|La disquette n'a pas pu être enregistrée : elle semble abîmée.\\nEssayez-en une autre.
Recording the floppy: do not take it out|Grabando el disquete: no lo saques|Diskette wird beschrieben: nicht herausnehmen|Registrazione del floppy: non toglierlo|Enregistrement de la disquette : ne la retirez pas
RECORDING DISK|GRABANDO DISQUETE|SCHREIBE DISKETTE|REGISTRO IL FLOPPY|ENREGISTREMENT
There is no Kickstart 3.x in the ROMs drawer|No hay un Kickstart 3.x en el cajón ROMs|Kein Kickstart 3.x in der Schublade ROMs|Nessun Kickstart 3.x nel cassetto ROMs|Pas de Kickstart 3.x dans le tiroir ROMs
There is no Kickstart 1.3 in the ROMs drawer|No hay un Kickstart 1.3 en el cajón ROMs|Kein Kickstart 1.3 in der Schublade ROMs|Nessun Kickstart 1.3 nel cassetto ROMs|Pas de Kickstart 1.3 dans le tiroir ROMs
This demo will be emulated on an Amiga 1200 (AGA)|Esta demo se emulará en un Amiga 1200 (AGA)|Diese Demo läuft emuliert auf einem Amiga 1200 (AGA)|Questa demo sarà emulata su un Amiga 1200 (AGA)|Cette démo sera émulée sur un Amiga 1200 (AGA)
This demo will be emulated on an Amiga 500 (OCS)|Esta demo se emulará en un Amiga 500 (OCS)|Diese Demo läuft emuliert auf einem Amiga 500 (OCS)|Questa demo sarà emulata su un Amiga 500 (OCS)|Cette démo sera émulée sur un Amiga 500 (OCS)
This disk needs the emulator, and there is no Kickstart for it.\\nPut a Kickstart 1.3 or 3.1 file in the ROMs drawer of DemoScout.|Este disco necesita el emulador, y no hay Kickstart para él.\\nPon un fichero Kickstart 1.3 o 3.1 en el cajón ROMs de DemoScout.|Diese Disk braucht den Emulator, und es gibt kein Kickstart dafür.\\nLege ein Kickstart 1.3 oder 3.1 in die Schublade ROMs von DemoScout.|Questo disco richiede l'emulatore, e non c'è un Kickstart.\\nMetti un file Kickstart 1.3 o 3.1 nel cassetto ROMs di DemoScout.|Cette disquette a besoin de l'émulateur, et il n'y a pas de Kickstart.\\nMettez un fichier Kickstart 1.3 ou 3.1 dans le tiroir ROMs de DemoScout.
There is no Amiga program inside this download.\\nOpen its drawer to see what it brings.|En esta descarga no hay ningún programa de Amiga.\\nAbre su cajón para ver qué trae.|In diesem Download ist kein Amiga-Programm.\\nÖffne die Schublade, um zu sehen, was drin ist.|In questo download non c'è nessun programma Amiga.\\nApri il cassetto per vedere cosa contiene.|Il n'y a pas de programme Amiga dans ce téléchargement.\\nOuvrez son tiroir pour voir ce qu'il contient.
PowerPC card found, but WarpOS is not installed yet.\\nInstall WarpUP to run the PowerPC demos.|Hay una tarjeta PowerPC, pero WarpOS aún no está instalado.\\nInstala WarpUP para ver las demos de PowerPC.|PowerPC-Karte gefunden, aber WarpOS ist noch nicht installiert.\\nInstalliere WarpUP für die PowerPC-Demos.|Scheda PowerPC trovata, ma WarpOS non è ancora installato.\\nInstalla WarpUP per vedere le demo PowerPC.|Carte PowerPC trouvée, mais WarpOS n'est pas encore installé.\\nInstallez WarpUP pour les démos PowerPC.
No PowerPC found on this Amiga.\\nPiStorm cannot emulate it yet, so real PowerPC demos will not run here.\\nYou can still browse them, and the ones for 68k with a graphics card do work.|No hay PowerPC en este Amiga.\\nPiStorm aún no lo emula, así que las demos PowerPC de verdad no funcionarán.\\nPuedes verlas en la lista, y las de 68k con tarjeta gráfica sí funcionan.|Kein PowerPC in diesem Amiga.\\nPiStorm kann ihn noch nicht emulieren, echte PowerPC-Demos laufen hier nicht.\\nDu kannst sie ansehen, und die für 68k mit Grafikkarte laufen.|Nessun PowerPC su questo Amiga.\\nPiStorm non lo emula ancora, quindi le vere demo PowerPC non funzioneranno.\\nPuoi comunque sfogliarle, e quelle 68k con scheda grafica funzionano.|Pas de PowerPC sur cet Amiga.\\nPiStorm ne l'émule pas encore, les vraies démos PowerPC ne tourneront pas ici.\\nVous pouvez les parcourir, et celles pour 68k avec carte graphique marchent.
Title|Título|Titel|Titolo|Titre
Group|Grupo|Gruppe|Gruppo|Groupe
Party|Party|Party|Party|Party
Find a group...|Busca un grupo...|Gruppe suchen...|Cerca un gruppo...|Chercher un groupe...
Find a party...|Busca una party...|Party suchen...|Cerca un party...|Chercher une party...
Party and, if you like, the year: Revision 2019|Party y, si quieres, el año: Revision 2019|Party und, wenn du willst, das Jahr: Revision 2019|Party e, se vuoi, l'anno: Revision 2019|Party et, si vous voulez, l'année : Revision 2019
Type the name of a group and press Return|Escribe el nombre de un grupo y pulsa Intro|Gruppennamen eingeben und Return drücken|Scrivi il nome di un gruppo e premi Invio|Tapez le nom d'un groupe puis Entrée
Years|Años|Jahre|Anni|Années
From|Desde|Von|Dal|De
To|Hasta|Bis|Al|À
Any|Todos|Alle|Tutti|Tous
No Amiga productions by that group|No hay producciones de Amiga de ese grupo|Keine Amiga-Produktionen von dieser Gruppe|Nessuna produzione Amiga di quel gruppo|Aucune production Amiga de ce groupe
No Amiga productions at that party|No hay producciones de Amiga en esa party|Keine Amiga-Produktionen auf dieser Party|Nessuna produzione Amiga a quel party|Aucune production Amiga à cette party
No party with that name|No hay ninguna party con ese nombre|Keine Party mit diesem Namen|Nessun party con quel nome|Aucune party avec ce nom
Updates|Actualizaciones|Aktualisierung|Aggiornamenti|Mises à jour
Check now|Buscar ahora|Jetzt suchen|Controlla ora|Vérifier
Checking...|Buscando...|Suche läuft...|Controllo...|Vérification...
Up to date|Al día|Aktuell|Aggiornato|À jour
Install version |Instalar la |Installiere |Installa la |Installer la 
Installing...|Instalando...|Installiere...|Installazione...|Installation...
Restart DemoScout|Reiniciar DemoScout|DemoScout neu starten|Riavvia DemoScout|Relancer DemoScout
 is out: you can install it in Preferences| ya está disponible: puedes instalarla en Preferencias| ist da: Installation in den Einstellungen| è disponibile: puoi installarla dalle Preferenze| est disponible : installez-la depuis les Préférences
No version published yet|Todavía no hay ninguna versión publicada|Noch keine Version veröffentlicht|Nessuna versione ancora pubblicata|Aucune version publiée pour l'instant
DemoScout is up to date|DemoScout está al día|DemoScout ist aktuell|DemoScout è aggiornato|DemoScout est à jour
DemoScout is updated: restart it to use the new version|DemoScout actualizado: reinícialo para usar la nueva versión|DemoScout ist aktualisiert: bitte neu starten|DemoScout aggiornato: riavvialo per usare la nuova versione|DemoScout est à jour : relancez-le pour utiliser la nouvelle version
The update is damaged: nothing was changed|La actualización está dañada: no se ha cambiado nada|Die Aktualisierung ist beschädigt: nichts wurde geändert|L'aggiornamento è danneggiato: nulla è stato modificato|La mise à jour est endommagée : rien n'a été modifié
Opening ko-fi.com/amigatronics in your browser. Thank you!|Abriendo ko-fi.com/amigatronics en tu navegador. ¡Gracias!|Öffne ko-fi.com/amigatronics im Browser. Danke!|Apro ko-fi.com/amigatronics nel browser. Grazie!|Ouverture de ko-fi.com/amigatronics dans le navigateur. Merci !
Thank you! https://ko-fi.com/amigatronics  (openurl.library or a browser is missing)|¡Gracias! https://ko-fi.com/amigatronics  (falta openurl.library o un navegador)|Danke! https://ko-fi.com/amigatronics  (openurl.library oder ein Browser fehlt)|Grazie! https://ko-fi.com/amigatronics  (manca openurl.library o un browser)|Merci ! https://ko-fi.com/amigatronics  (openurl.library ou navigateur absent)
The demo has finished. Average speed: |La demo ha terminado. Velocidad media: |Die Demo ist zu Ende. Durchschnittstempo: |La demo è finita. Velocità media: |La démo est terminée. Vitesse moyenne : 
. It would run smoother on a Pi 4 or CM4|. Iría más fluida con una Pi 4 o CM4|. Mit Pi 4 oder CM4 liefe sie flüssiger|. Con Pi 4 o CM4 sarebbe più fluida|. Mieux avec un Pi 4 ou CM4
Something went wrong|Algo ha fallado|Etwas ist schiefgegangen|Qualcosa è andato storto|Quelque chose a échoué
No TCP/IP stack (bsdsocket.library)|No hay red TCP/IP (bsdsocket.library)|Kein TCP/IP-Stack (bsdsocket.library)|Nessuno stack TCP/IP (bsdsocket.library)|Pas de pile TCP/IP (bsdsocket.library)
AmiSSL 6 is not installed|AmiSSL 6 no está instalado|AmiSSL 6 ist nicht installiert|AmiSSL 6 non è installato|AmiSSL 6 n'est pas installé
AmiSSL 6.1 or newer is needed|Hace falta AmiSSL 6.1 o posterior|AmiSSL 6.1 oder neuer wird benötigt|Serve AmiSSL 6.1 o successivo|AmiSSL 6.1 ou plus récent est requis
Out of memory|Falta memoria|Zu wenig Speicher|Memoria esaurita|Mémoire insuffisante
Cancelled|Cancelado|Abgebrochen|Annullato|Annulé
Connection lost|Conexión perdida|Verbindung verloren|Connessione persa|Connexion perdue
The server stopped answering|El servidor ha dejado de responder|Der Server antwortet nicht mehr|Il server non risponde più|Le serveur ne répond plus
Incomplete download|Descarga incompleta|Download unvollständig|Download incompleto|Téléchargement incomplet
Pouet sent an empty list|Pouet ha enviado una lista vacía|Pouet hat eine leere Liste geschickt|Pouet ha inviato una lista vuota|Pouet a envoyé une liste vide
No Amiga productions with that name|No hay producciones de Amiga con ese nombre|Keine Amiga-Produktionen mit diesem Namen|Nessuna produzione Amiga con quel nome|Aucune production Amiga avec ce nom
Production not found on Pouet|Producción no encontrada en Pouet|Produktion nicht auf Pouet gefunden|Produzione non trovata su Pouet|Production introuvable sur Pouet
The link opens a web page, not a file|El enlace abre una página web, no un fichero|Der Link öffnet eine Webseite, keine Datei|Il link apre una pagina web, non un file|Le lien ouvre une page web, pas un fichier
Sound in emulation|Sonido en emulación|Ton in Emulation|Audio in emulazione|Son en émulation
The new sound output will be used in the next demo|La nueva salida de sonido se usará en la próxima demo|Die neue Tonausgabe gilt ab der nächsten Demo|La nuova uscita audio sarà usata dalla prossima demo|La nouvelle sortie son servira dès la prochaine démo
Emulated demos will sound through AHI|Las demos emuladas sonarán por AHI|Emulierte Demos laufen über AHI|Le demo emulate useranno AHI|Les démos émulées passeront par AHI
Emulated demos will sound through Paula|Las demos emuladas sonarán por Paula|Emulierte Demos laufen über Paula|Le demo emulate useranno Paula|Les démos émulées passeront par Paula
AHI could not be used: this demo sounds through Paula|No se ha podido usar AHI: esta demo suena por Paula|AHI nicht nutzbar: diese Demo läuft über Paula|Impossibile usare AHI: questa demo usa Paula|AHI inutilisable : cette démo passe par Paula
AHI is not installed on this Amiga.\\nIt is only needed to play the demos through a sound card or another AHI output.\\n\\nDownload it from Aminet (about 800 KB) and install it now?|AHI no está instalado en este Amiga.\\nSolo hace falta para oír las demos por una tarjeta de sonido u otra salida de AHI.\\n\\n¿Lo descargo de Aminet (unos 800 KB) y lo instalo ahora?|AHI ist auf diesem Amiga nicht installiert.\\nEs wird nur für die Tonausgabe über eine Soundkarte oder einen anderen AHI-Ausgang gebraucht.\\n\\nJetzt aus dem Aminet laden (etwa 800 KB) und installieren?|AHI non è installato su questo Amiga.\\nServe solo per ascoltare le demo da una scheda audio o da un'altra uscita AHI.\\n\\nScaricarlo da Aminet (circa 800 KB) e installarlo ora?|AHI n'est pas installé sur cet Amiga.\\nIl ne sert qu'à écouter les démos par une carte son ou une autre sortie AHI.\\n\\nLe télécharger depuis Aminet (environ 800 Ko) et l'installer maintenant ?
Downloading AHI...|Descargando AHI...|AHI wird geladen...|Scaricamento di AHI...|Téléchargement d'AHI...
From now on DemoScout writes down how each demo you watch in Emulation runs.\\n\\nPlay the demo that fails, stop it, and send the file with its name,\\nfrom the Logs drawer of DemoScout, to amigatronics@amigatronics.com\\n\\nNothing personal is written, and nothing is sent by itself.\\nWhen you finish you can turn it off here, in Preferences.|A partir de ahora DemoScout apunta cómo va cada demo que veas en Emulación.\\n\\nPon la demo que te falla, párala y manda el archivo que lleva su nombre,\\nen el cajón Logs de DemoScout, a amigatronics@amigatronics.com\\n\\nNo se apunta nada personal ni se envía nada solo.\\nCuando termines puedes desactivarlo aquí mismo, en Preferencias.|Ab jetzt notiert DemoScout, wie jede Demo in der Emulation läuft.\\n\\nStarte die Demo, die Probleme macht, stoppe sie und schicke die Datei mit ihrem Namen\\naus der Schublade Logs von DemoScout an amigatronics@amigatronics.com\\n\\nEs wird nichts Persönliches notiert und nichts von selbst verschickt.\\nDanach kannst du es hier in den Einstellungen wieder ausschalten.|Da ora DemoScout annota come va ogni demo che guardi in Emulazione.\\n\\nAvvia la demo che non funziona, fermala e manda il file con il suo nome,\\nnel cassetto Logs di DemoScout, a amigatronics@amigatronics.com\\n\\nNon si annota nulla di personale e nulla viene inviato da solo.\\nQuando hai finito puoi disattivarlo qui, nelle Preferenze.|DemoScout note désormais comment tourne chaque démo vue en Émulation.\\n\\nLancez la démo qui pose problème, arrêtez-la et envoyez le fichier à son nom,\\ndans le tiroir Logs de DemoScout, à amigatronics@amigatronics.com\\n\\nRien de personnel n'est noté et rien n'est envoyé tout seul.\\nEnsuite, vous pouvez le désactiver ici, dans les Préférences.
AHI is installed: the emulated demos will sound through it|AHI ya está instalado: las demos emuladas sonarán por él|AHI ist installiert: emulierte Demos laufen jetzt darüber|AHI è installato: le demo emulate lo useranno|AHI est installé : les démos émulées l'utiliseront
LOADING AHI|BAJANDO AHI|LADE AHI|SCARICO AHI|CHARGEMENT AHI
INSTALLING AHI|INSTALANDO AHI|INSTALLIERE AHI|INSTALLO AHI|INSTALLATION AHI
The AHI package is not the expected one: nothing was changed|El paquete de AHI no es el esperado: no se ha cambiado nada|Unerwartetes AHI-Paket: nichts wurde geändert|Il pacchetto AHI non è quello previsto: nessuna modifica|Paquet AHI inattendu : rien n'a été modifié
There is no Kickstart 1.3 in the ROMs drawer of DemoScout.\\nWithout it, this Amiga 500 demo will be emulated on an Amiga 1200,\\nwhich is quite a lot slower and may look wrong.\\n\\nCopy the file there with any name when you can. Watch the demo anyway?|No hay un Kickstart 1.3 en el cajón ROMs de DemoScout.\\nSin él, esta demo de Amiga 500 se emulará en un Amiga 1200,\\nque va bastante más lento y puede verse mal.\\n\\nCopia allí el fichero, con cualquier nombre, cuando puedas. ¿Ver la demo igualmente?|In der Schublade ROMs von DemoScout fehlt ein Kickstart 1.3.\\nOhne es wird diese Amiga-500-Demo auf einem Amiga 1200 emuliert,\\nwas deutlich langsamer ist und falsch aussehen kann.\\n\\nKopiere die Datei bei Gelegenheit dorthin, der Name ist egal. Demo trotzdem ansehen?|Nel cassetto ROMs di DemoScout non c'è un Kickstart 1.3.\\nSenza, questa demo per Amiga 500 sarà emulata su un Amiga 1200,\\nmolto più lento e con possibili difetti.\\n\\nCopia lì il file, con qualsiasi nome, quando puoi. Guardare comunque la demo?|Il n'y a pas de Kickstart 1.3 dans le tiroir ROMs de DemoScout.\\nSans lui, cette démo Amiga 500 sera émulée sur un Amiga 1200,\\nce qui est bien plus lent et peut mal s'afficher.\\n\\nCopiez-y le fichier, sous n'importe quel nom, dès que possible. Voir la démo quand même ?
. It would run faster with a Kickstart 1.3 in the ROMs drawer|. Iría más rápida con un Kickstart 1.3 en el cajón ROMs|. Mit Kickstart 1.3 in der Schublade ROMs liefe sie schneller|. Con un Kickstart 1.3 nel cassetto ROMs sarebbe più veloce|. Plus rapide avec un Kickstart 1.3 dans le tiroir ROMs
'''
L+=[('català','Català'),('galego','Galego'),('euskara','Euskara'),('polski','Polski')]
os.makedirs('Languages',exist_ok=True)
R=[l.split('|') for l in T.split('\n') if l.strip()]
X=[l.rstrip('\n').replace('\\\\n','\\n').split('|') for l in open('lang2.txt',encoding='utf8') if l.strip()]
assert len(X)==len(R),(len(X),len(R))
for r,x in zip(R,X):
    assert len(r)==5 and len(x)==4,(r,x); r+=x
    for t in r[1:]: assert t.count('\\n')==r[0].count('\\n') and t.endswith(' ')==r[0].endswith(' '),(r[0],t)
for k,(f,n) in enumerate(L):
    o='# '+n+'\n'+('#charset iso-8859-2\n' if f=='polski' else '')
    for r in R:
        o+=r[0]+'\n'+r[k+1]+'\n'
    open('Languages/'+f,'wb').write(o.encode('iso-8859-2' if f=='polski' else 'latin-1'))
print(len(R),'textos',len(L)+1,'idiomas')
if '-v' in sys.argv:
    for r in R: print(r[0][:30],'|',r[5][:30])
