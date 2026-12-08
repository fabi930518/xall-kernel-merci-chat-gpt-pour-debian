# Linux XALL pour Debian

[**Télécharger la préversion 7.3.4-xall-rebuild1**](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/tag/v7.3.4-xall-rebuild1) · [Guide Debian et rEFInd](docs/installation-debian.md) · [rEFInd XALL dans le BIOS](boot/refind-xall/README.md) · [Prototype EFI](boot/prototype/README.md)

XALL intègre à Linux un moteur d’arithmétique dont la largeur est choisie par le programme. Dans cette préversion, les dix autotests du noyau ont réussi, de 8 à 4096 bits, dont 16 bits. Le noyau et ses modules visent **x86-64**. Les paquets Debian portent l’étiquette **`xall`** ; cette étiquette ne change pas l’architecture du processeur.

Avant d’installer les paquets locaux sur Debian amd64, déclarez cette étiquette : **`sudo dpkg --add-architecture xall`**. Le [guide](docs/installation-debian.md) explique la vérification, l’installation sans suppression, l’initramfs et les deux entrées rEFInd.

## Paquets, sources et fichiers de démarrage

| Téléchargement | Rôle |
| --- | --- |
| [Noyau : `linux-image-xall-rebuild`](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/download/v7.3.4-xall-rebuild1/linux-image-xall-rebuild_7.3.4-24.rebuild1_xall.deb) | Image `vmlinuz`, configuration et carte des symboles. À installer avec les modules de la même version. |
| [Modules : `linux-modules-xall-rebuild`](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/download/v7.3.4-xall-rebuild1/linux-modules-xall-rebuild_7.3.4-24.rebuild1_xall.deb) | Les 4 220 modules du noyau `7.3.4-xall-rebuild1`. |
| [Base : `linux-base-xall`](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/download/v7.3.4-xall-rebuild1/linux-base-xall_7.3.4-24.rebuild1_xall.deb) | Métapaquet facultatif qui sélectionne l’image et ses modules. Il ne remplace pas le paquet Debian `linux-base`. |
| [Paquet : `refind-xall`](boot/refind-xall/refind-xall_0.1~rebuild1_xall.deb) | Modèle et diagnostic ; voir le [guide UEFI et Secure Boot](boot/refind-xall/README.md) pour reproduire le démarrage. |
| [En-têtes du noyau](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/tag/v7.3.4-xall-rebuild1-headers) | Pour compiler des modules externes ; pas nécessaires pour démarrer. |
| [Sources et script de reconstruction](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/download/v7.3.4-xall-rebuild1/XALL-7.3.4-rebuild1-sources.tar) | Base Debian, modifications XALL et configuration du noyau. |

[Vérifier les téléchargements avec SHA-256](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/download/v7.3.4-xall-rebuild1/SHA256SUMS.github). Le [guide de démarrage](docs/installation-debian.md) explique l’initramfs, GRUB et rEFInd. Voir aussi le [modèle de menu rEFInd](boot/refind.conf.example) et le [rôle des fichiers EFI](boot/README.md).

Le [prototype EFI et son paquet autonome](boot/prototype/README.md) sont séparés de Linux : ils exécutent le programme invité XALL à 17 et 257 bits, puis reviennent à rEFInd.
