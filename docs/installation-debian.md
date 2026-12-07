# Installer Linux XALL sur Debian amd64

Cette préversion vise les **PC x86-64 UEFI**. Elle ne remplace ni le noyau Debian de secours ni le chargeur actuel. Avant un essai, gardez une entrée Debian fonctionnelle et, si possible, une clé Debian Live.

## 1. Déclarer l’architecture de paquet `xall`

~~~sh
dpkg --print-architecture
sudo dpkg --add-architecture xall
dpkg --print-foreign-architectures
~~~

La première commande doit afficher `amd64`. Après l’ajout, la dernière doit contenir `xall`. Si c’est déjà le cas, inutile de refaire l’ajout. Sans cette déclaration, APT ou dpkg peut refuser les paquets marqués `Architecture: xall`. C’est une **étiquette de paquet**, pas un changement d’architecture du CPU. Il n’y a pas de dépôt Debian officiel pour `xall` : les fichiers s’installent localement. N’utilisez pas `--force-architecture`. [Documentation Debian de dpkg](https://manpages.debian.org/trixie/dpkg/dpkg.1.en.html).

## 2. Installer l’image et ses modules ensemble

Téléchargez les deux fichiers de la [préversion principale](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/tag/v7.3.4-xall-rebuild1) et `SHA256SUMS.github`. Dans le dossier des téléchargements :

~~~sh
sha256sum --ignore-missing -c SHA256SUMS.github
sudo apt -s --no-remove install \
  ./linux-image-xall-rebuild_7.3.4-24.rebuild1_xall.deb \
  ./linux-modules-xall-rebuild_7.3.4-24.rebuild1_xall.deb
~~~

Vérifiez que **les deux fichiers** ont la mention `OK`, et qu’APT ne propose **aucun retrait ni rétrogradage**. Si tout correspond, relancez uniquement la commande APT sans `-s`. Les noms téléchargés sur GitHub ont un point avant `rebuild1` ; la version enregistrée dans dpkg contient un tilde (`7.3.4-24~rebuild1`). Pour réinstaller ces deux versions à l’identique, ajoutez `--reinstall` à la commande APT, **sans retirer le noyau d’abord**.

Le paquet de base et les [en-têtes](https://github.com/fabi930518/xall-kernel-merci-chat-gpt-pour-debian/releases/tag/v7.3.4-xall-rebuild1-headers) sont facultatifs pour démarrer. Ne supprimez pas le noyau Debian de secours et ne lancez pas `apt autoremove` pour résoudre un conflit de dépendances.

## 3. Préparer l’initramfs et GRUB

~~~sh
k=7.3.4-xall-rebuild1
if [ -e "/boot/initrd.img-$k" ]; then
  sudo update-initramfs -u -k "$k"
else
  sudo update-initramfs -c -k "$k"
fi
~~~

Si GRUB vous sert aussi de secours, lancez `sudo update-grub` après réussite et vérifiez qu’il a retrouvé `vmlinuz-7.3.4-xall-rebuild1` et `initrd.img-7.3.4-xall-rebuild1`. Cette commande **ne modifie pas** le menu rEFInd. Si rEFInd pointe vers une copie de l’initramfs sur la partition EFI, elle n’est pas synchronisée automatiquement. Gardez la copie qui fonctionne si vous ne disposez pas de l’espace pour préparer et vérifier sa remplaçante à côté.

## 4. Distinguer les deux entrées rEFInd

- **Linux XALL** démarre le système. Le [modèle Linux](../boot/refind.conf.example) demande un noyau, son initramfs correspondant et l’UUID du système de fichiers racine de **cette machine**. La partition et les chemins doivent correspondre à ceux réellement utilisés par rEFInd. Ne remplacez pas un `refind.conf` complet par le modèle.
- **Prototype XALL** teste des instructions XALL à 17 et 257 bits. Le [prototype EFI](../boot/prototype/README.md) affiche les résultats 10 secondes et revient à rEFInd. Il n’utilise ni `root=`, ni GRUB, ni initramfs. Il ne lance pas Linux.

Avant toute modification, vérifiez l’entrée utilisée avec `sudo efibootmgr -v` et la partition EFI avec `findmnt -M /boot/efi`. L’entrée UEFI désigne le chargeur ; à l’intérieur de rEFInd, les entrées sont dans son menu. Si `scanfor manual` est actif, copier un fichier EFI ne suffit pas : il faut une entrée `menuentry`. Sauvegardez la configuration, gardez Linux par défaut et ne remplacez pas shim, MokManager ni le fichier de secours `EFI/BOOT/BOOTX64.EFI`.

Avec Secure Boot, utilisez des images validées par votre chaîne de confiance. Les fichiers publics de ce projet n’incluent ni clé privée ni signature reconnue sur toutes les machines. Vérifiez le certificat local avec `mokutil --test-key` si vous utilisez une chaîne shim/MOK et vérifiez la signature des copies avant l’essai. N’inscrivez que votre propre certificat public de confiance, jamais une clé privée. Ne désactivez pas Secure Boot pour faire passer un fichier refusé. [Démarrage sécurisé Debian](https://wiki.debian.org/fr/SecureBoot).

Après le démarrage de **Linux XALL**, vérifiez avec `uname -r` : il doit afficher `7.3.4-xall-rebuild1`. `uname -m` affiche normalement `x86_64`.
