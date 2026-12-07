# Linux XALL pour Debian

[**Télécharger la préversion 7.3.4-xall-rebuild1**](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/tag/v7.3.4-xall-rebuild1) · [Guide Debian et rEFInd](docs/installation-debian.md) · [Prototype EFI](boot/prototype/README.md)

XALL intègre à Linux un moteur d’arithmétique dont la largeur est choisie par le programme. Dans cette préversion, les dix autotests du noyau ont réussi, de 8 à 4096 bits, dont 16 bits. Le noyau et ses modules visent **x86-64**. Les paquets Debian portent l’étiquette **`xall`** ; cette étiquette ne change pas l’architecture du processeur.

Avant d’installer les paquets locaux sur Debian amd64, déclarez cette étiquette : **`sudo dpkg --add-architecture xall`**. Le [guide](docs/installation-debian.md) explique la vérification, l’installation sans suppression, l’initramfs et les deux entrées rEFInd.

Les [en-têtes](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/tag/v7.3.4-xall-rebuild1-headers) sont disponibles séparément pour compiler des modules externes. Le prototype EFI exécute un programme invité XALL à 17 et 257 bits, puis revient au menu. Il ne remplace pas Linux.
