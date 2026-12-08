# rEFInd XALL dans le menu UEFI (BIOS)

Cette procédure décrit la chaîne qui a démarré Linux XALL sur le PC Intel du projet avec Secure Boot. Elle est distincte du prototype `bootxall.efi` et du GRUB du labo.

## 1. Paquet Debian facultatif

Le [paquet `refind-xall`](refind-xall_0.1~rebuild1_xall.deb) fournit un modèle de menu et la commande de diagnostic `refind-xall-check`. Il **n’installe pas le binaire rEFInd**, ne crée pas d’entrée UEFI et ne modifie aucun fichier de la partition EFI. Les [sources du paquet](src/) et sa [somme SHA-256](SHA256SUMS) sont fournies.

Depuis le dossier où les fichiers ont été téléchargés :

```sh
sha256sum -c SHA256SUMS
sudo dpkg --add-architecture xall
sudo apt -s --no-remove install './refind-xall_0.1~rebuild1_xall.deb'
```

Si la simulation est correcte, relancez la commande APT sans `-s`. Pour lire les entrées et chemins existants, lancez `sudo refind-xall-check`.

## 2. Chaîne Secure Boot testée sur le PC

Sur un PC **x86-64 UEFI**, préparez un dossier `EFI/XALL-REFIND-SB` distinct sur la partition système EFI (ESP). Laissez les dossiers Debian, rEFInd et `EFI/BOOT` existants intacts.

| Fichier dans `EFI/XALL-REFIND-SB` | Ce qu’il contient |
| --- | --- |
| `shimx64.efi` | Shim signé issu de Debian. C’est la cible de l’entrée UEFI. |
| `mmx64.efi` | MokManager signé, fourni avec ce shim. |
| `grubx64.efi` | **Le binaire rEFInd**, signé par une clé de confiance pour shim. Ce nom est attendu par le shim x64 ; ce fichier n’est pas GRUB. |
| `vmlinuz-xall.efi` | Noyau XALL `7.3.4-xall-rebuild1` avec stub EFI, signé. |
| `initrd.img` | Copie de l’initramfs du même noyau. Vérifiez l’espace libre de l’ESP avant la copie. |
| `refind.conf` | [Modèle de menu](../refind.conf.example) à adapter avec l’UUID du système de fichiers racine, pas avec celui de l’ESP. |

Utilisez [shim-signed](https://packages.debian.org/trixie/shim-signed) et ses [fichiers compagnons](https://packages.debian.org/trixie/shim-helpers-amd64-signed). Si vous signez localement rEFInd et le noyau XALL avec `sbsign`, vérifiez les deux signatures avec `sbverify --cert` et l’inscription du **certificat public** avec `sudo mokutil --test-key chemin/vers/certificat.der`. Les fichiers signés localement et les clés du PC ne sont pas fournis dans le dépôt. Gardez Secure Boot activé et suivez le [guide Debian Secure Boot](https://wiki.debian.org/fr/SecureBoot) pour inscrire votre propre certificat si nécessaire.

## 3. Faire apparaître rEFInd XALL dans l’UEFI

Le firmware enregistre **une entrée vers shim**. Le menu Linux XALL, lui, vient de `refind.conf`. Vérifiez d’abord les entrées existantes et le disque qui porte l’ESP :

```sh
findmnt -M /boot/efi -o SOURCE,FSTYPE,TARGET
lsblk -o PATH,PKNAME,PARTN,PARTUUID
sudo efibootmgr -v
```

Si cette entrée n’existe pas et que tous les fichiers ont été vérifiés, remplacez `/dev/DISQUE` par le **disque entier** qui porte l’ESP et `NUMERO` par son numéro de partition :

```sh
sudo efibootmgr --create-only --disk /dev/DISQUE --part NUMERO \
  --label 'rEFInd XALL Secure Boot - test' \
  --loader '\EFI\XALL-REFIND-SB\shimx64.efi'
```

Repérez le numéro `BootXXXX` donné par `efibootmgr`. Utilisez `sudo efibootmgr --bootnext XXXX` pour un essai d’un seul démarrage, sans changer l’ordre permanent. Sélectionnez **XALL Secure Boot - test** dans rEFInd. Après démarrage, vérifiez `sudo efibootmgr -v` (`BootCurrent`), `mokutil --sb-state` et `uname -r`. Le numéro observé sur le PC de référence était `0002` ; il peut être différent ailleurs.

Après un essai réussi, placez l’entrée dans l’ordre de démarrage depuis le firmware si nécessaire, en conservant les entrées de secours. Certains firmwares n’affichent pas une entrée tant qu’elle n’est pas dans `BootOrder`. Aucune désinstallation de GRUB n’est requise pour cette chaîne. [Manuel d’efibootmgr](https://manpages.debian.org/trixie/efibootmgr/efibootmgr.8.en.html).

## Variante facultative : XALL - test ppfeaturemask

Cette [entrée supplémentaire](ppfeaturemask.conf.example) a démarré depuis rEFInd classique sur le PC de référence. Elle lance **le même noyau XALL et le même initramfs** que l’entrée normale. Seules les options du pilote graphique changent.

Pour l’essayer, ajoutez le bloc au `refind.conf` de l’instance rEFInd que vous utilisez, sans remplacer le fichier ni modifier l’entrée par défaut. Remplacez `UUID_RACINE` par l’UUID de votre système de fichiers racine et vérifiez que les chemins EFI correspondent à votre installation.

Cette variante est destinée au matériel AMD CIK testé. `radeon.cik_support=0` et `amdgpu.cik_support=1` sélectionnent le pilote `amdgpu` pour cette famille de GPU. `amdgpu.ppfeaturemask=0xffffffff` remplace le masque de fonctionnalités d’alimentation choisi par le pilote. Ce n’est pas un réglage recommandé par défaut : gardez l’entrée normale pour les autres machines ou si la variante provoque un problème graphique. [Paramètres du pilote AMDGPU](https://docs.kernel.org/gpu/amdgpu/module-parameters.html).

## Sauvegarde avant une mise à jour ou une restauration

**Ne comptez pas sur Timeshift seul pour récupérer le démarrage de XALL.** rEFInd charge `vmlinuz-xall.efi` et `initrd.img` depuis la partition EFI, séparément des fichiers de `/boot` et des modules du système. Si une restauration remet ces derniers à une ancienne version sans restaurer les copies EFI correspondantes, rEFInd peut charger un noyau ou un initramfs qui ne correspond plus au système restauré. [Timeshift](https://github.com/linuxmint/timeshift#readme) sert surtout à revenir à un état précédent du système ; il exclut les fichiers personnels par défaut.

1. Pendant que XALL démarre, utilisez [Rescuezilla](https://rescuezilla.com/) depuis une clé USB pour créer une **image du disque système sur un disque externe**. Incluez la partition EFI qui contient `EFI/XALL-REFIND-SB`, ainsi que `/boot` s’il est séparé. Si l’une de ces partitions est sur un autre disque, sauvegardez-la aussi au même moment. L’ISO est celle de la clé de secours, pas le format de la sauvegarde.
2. Vérifiez l’image avant de vous y fier. Avant toute restauration, identifiez le disque cible : restaurer une image peut écraser les données qui s’y trouvent.
3. Conservez une copie chiffrée, hors du dépôt Git, des clés locales et une note de la sortie d’`efibootmgr -v`. L’image ne sauvegarde pas les entrées UEFI ni les inscriptions MOK stockées dans le firmware. Après un changement de carte mère ou une remise à zéro du firmware, il peut falloir recréer l’entrée rEFInd XALL et réinscrire le certificat public.

Après restauration, vérifiez que le noyau chargé par rEFInd, son initramfs et les modules installés correspondent. Sur le PC de référence, `uname -r` doit afficher `7.3.4-xall-rebuild1` pour cette préversion.

## Reconstruire le paquet de diagnostic

```sh
cd boot/refind-xall
dpkg-deb --root-owner-group --build src 'refind-xall_0.1~rebuild1_xall.deb'
```

Cette reconstruction du paquet de diagnostic n’effectue aucune installation. La somme publiée correspond au fichier téléchargé, pas nécessairement à une reconstruction locale.
