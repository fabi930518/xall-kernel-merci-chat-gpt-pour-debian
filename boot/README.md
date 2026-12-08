# Démarrage UEFI de XALL

Pour Debian sur PC x86-64. Télécharger les paquets et les sources depuis la [préversion XALL 7.3.4 · rebuild1](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/tag/v7.3.4-xall-rebuild1).

## rEFInd : démarrer XALL sans GRUB

La [procédure rEFInd XALL dans le menu UEFI](refind-xall/README.md) décrit la chaîne Secure Boot testée sur le PC et donne accès au paquet de diagnostic.

Le [modèle `refind.conf.example`](refind.conf.example) décrit une entrée rEFInd de test. Elle charge le noyau XALL (`vmlinuz-xall.efi`) et son initramfs (`initrd.img`) depuis la partition EFI. L’UUID de la racine est propre à chaque installation. Tester dans un dossier séparé et garder le démarrage Debian fonctionnel.

Sur x86-64, un noyau compilé avec le stub EFI peut être copié sous un nom en `.efi` : c’est toujours le même noyau, pas un deuxième chargeur. Voir la [documentation du noyau Linux](https://docs.kernel.org/7.3/admin-guide/efi-stub.html). Le noyau et les chargeurs utilisés avec Secure Boot doivent être reconnus par la chaîne de confiance locale. La préversion ne fournit ni signature valable pour toutes les machines ni clé privée.

## À quoi correspondent les anciens noms EFI ?

| Nom | Rôle |
| --- | --- |
| `BOOTXALL.EFI` / `shimxall.efi` | Dans la sauvegarde XALL, deux copies identiques du shim Debian. Le nom XALL ne les rend pas spécifiques au noyau. |
| `mmxall.efi` | Le gestionnaire de clés MOK de Debian, séparé du noyau. Pour une installation compatible, prendre le compagnon du shim dans le [paquet Debian officiel](https://packages.debian.org/trixie/shim-helpers-amd64-signed). |
| `grubxall.efi` | Ancien GRUB de test, distinct de rEFInd. Il embarque une configuration de relais qui cherche le noyau et ouvre un `grub.cfg` externe. Il n’embarque ni le noyau ni l’initramfs. |
| `grubx64.efi` | Nom que le shim Debian peut attendre pour son second étage. Dans une chaîne de test rEFInd, ce nom peut désigner rEFInd et non GRUB. |
| `BOOTX64.EFI` | Nom de secours x86-64 du firmware quand le fichier se trouve dans `EFI/BOOT`. Ne pas remplacer un fichier de secours déjà fonctionnel pour ajouter un menu XALL. |

Les anciens binaires de sauvegarde ne sont pas redistribués ici. Prendre le [shim depuis Debian](https://packages.debian.org/trixie/shim-signed) si la chaîne choisie en a besoin. Garder Secure Boot et le démarrage de secours dans leur état connu lorsqu’on ajoute une entrée de menu.
