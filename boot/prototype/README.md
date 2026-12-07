# Prototype XALL EFI : résultat visible

Le [binaire non signé](dist/bootxall-visible.efi) est une application UEFI **x86-64** qui exécute le même programme invité XALL à **17 et 257 bits**. Les résultats restent à l’écran 10 secondes avant le retour à rEFInd. Ce n’est ni GRUB, ni un lanceur du noyau Linux, ni un remplaçant de shim. Le [journal rEFInd en VM](test-refind.txt) et les [sources](src/) sont inclus. Les deux messages `BOOT OK` ont également été observés sur un PC x86-64.

## Paquet Debian facultatif

Téléchargez le [paquet autonome](dist/grub-efi-xall-prototype_0.1~proto2_xall.deb) et ses [sommes SHA-256](dist/SHA256SUMS). Déclarez d’abord `xall` comme expliqué dans le [guide](../../docs/installation-debian.md). Puis, dans le dossier du fichier :

~~~sh
sha256sum --ignore-missing -c SHA256SUMS
sudo apt -s --no-remove install ./grub-efi-xall-prototype_0.1~proto2_xall.deb
~~~

Le bilan doit prévoir seulement l’ajout ou la mise à jour de `grub-efi-xall-prototype`, sans retrait ni rétrogradage. Relancez APT sans `-s` seulement si c’est le cas. Le paquet dépose le binaire dans `/usr/lib/grub-efi-xall-prototype/bootxall.efi`. Il n’a pas de dépendance GRUB, ne remplace aucun noyau et ne modifie ni l’EFI ni le BIOS.

## Essai recommandé : VM

Sur Debian de test, construire avec Python 3, make, GCC, GNU EFI et la chaîne MinGW x86-64. Dans `src` : `make all test`. Avec QEMU, OVMF et rEFInd, `./test-uefi.sh refind` recrée le menu et démarre le prototype sur un disque temporaire. `bash build-deb.sh` reconstruit le paquet.

## Entrée facultative sur un PC déjà configuré

Sur une chaîne rEFInd fonctionnelle, la copie EFI et l’entrée de menu sont séparées de l’installation du paquet. Pour un essai sous Secure Boot, signez le binaire avec une clé que **votre chaîne de démarrage** reconnaît et vérifiez la signature ; n’envoyez jamais la clé privée. Par exemple, avec une clé et un certificat PEM existants, depuis leur dossier :

~~~sh
sbsign --key XALL.key --cert XALL.crt \
  --output bootxall-signe.efi /usr/lib/grub-efi-xall-prototype/bootxall.efi
sbverify --cert XALL.crt bootxall-signe.efi
~~~

Après vérification, placez la copie signée dans un dossier de test distinct sur la **partition EFI utilisée par rEFInd**, par exemple `EFI/XALL-TEST/bootxall.efi`. Sauvegardez puis ajoutez à la configuration active, **sans effacer le menu existant** :

~~~text
menuentry "Prototype XALL" {
    loader /EFI/XALL-TEST/bootxall.efi
}
~~~

Ce chemin suppose que l’application et rEFInd sont sur la même partition EFI. Gardez l’entrée Linux habituelle par défaut. Si l’essai échoue, utilisez cette entrée ou Debian en secours ; n’écrasez aucun autre fichier EFI.
