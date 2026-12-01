# Playing Sonic 3 A.I.R. on iPhone or iPad (no Mac needed)

This guide shows how to put the **Sonic 3 A.I.R.** app on your iPhone or iPad and play it with **your own** Sonic 3 & Knuckles ROM.

> **The ROM does not come with the app.** Sonic 3 A.I.R. needs the file `Sonic_Knuckles_wSonic3.bin` from a copy of Sonic 3 & Knuckles that you own (the Steam version). This project never shares that file, and you shouldn't download it from websites.

Sonic 3 A.I.R. is made by **Eukaryot** (<https://sonic3air.org>). The earlier Mac/iOS work is by **Sappharad**. This iPhone version is an unofficial fan port, so it might have bugs. If something breaks, `log.txt` (see the end of this guide) helps a lot.

---

## 1. What you need

- **An iPhone or iPad** with iOS 14 or newer (iPhone 12 / A14 is great).
- **A free Apple ID.** The one you already use for the App Store is fine. Some people make a separate one just for sideloading.
- **Your own `Sonic_Knuckles_wSonic3.bin`** (step 6 shows where it comes from).
- **A computer for one step** (a Windows PC is fine, borrowing one is fine). iPhones only let you install apps from outside the App Store if a computer helps once at the start. After that, SideStore can keep the app working without the computer.

## 2. Download the app file (`Sonic3AIR-iOS.ipa`)

1. Open the **Releases** page of this project on GitHub (the "Releases" link on the right side of the main page).
2. Find the newest release whose name starts with **`ios-v`**.
3. Under **Assets**, tap or click **`Sonic3AIR-iOS.ipa`** to download it (about 140 MB, most of it is the remastered music).

The `.ipa` is "unsigned". That's normal: the install tool signs it with your Apple ID while it installs.

## 3. Install the app (pick ONE way)

### Way A: SideStore (best if you don't have your own computer)

SideStore is an app on your iPhone that installs and refreshes other apps **by itself**, without a computer, after a **one-time setup** that needs a computer.

1. Follow the official setup guide at <https://sidestore.io> (on the computer: you install SideStore with their installer, and create a "pairing file"). Ask a parent or friend to help with this part if you need to.
2. Download `Sonic3AIR-iOS.ipa` **on your iPhone** (open the Releases page in Safari, tap the file, it goes into the Files app's **Downloads** folder).
3. Open **SideStore**, go to **My Apps**, tap **+**, and choose `Sonic3AIR-iOS.ipa`.
4. Wait until it's done. Sonic 3 A.I.R. is now on your Home Screen.

### Way B: AltStore

Like SideStore, but it needs the computer (with **AltServer** running) on the same Wi-Fi to refresh apps every 7 days.

1. Install **AltServer** on a Windows PC or Mac from <https://altstore.io> and use it to put **AltStore** on your iPhone (follow their guide).
2. In AltStore, go to **My Apps**, tap **+** and choose `Sonic3AIR-iOS.ipa`.

### Way C: Sideloadly (on a Windows PC)

1. **Windows only:** install **iTunes** and **iCloud** from Apple's website (the versions Sideloadly links to, *not* the Microsoft Store ones).
2. Install **Sideloadly** from <https://sideloadly.io>.
3. Plug your iPhone into the PC with its cable. If the iPhone asks **"Trust This Computer?"**, tap **Trust** and enter your passcode.
4. Open Sideloadly, drag **`Sonic3AIR-iOS.ipa`** into its window, type your **Apple ID** email, and click **Start**.
5. Type your Apple ID password when it asks (and the two-factor code, if your phone shows one).
6. Wait until it says **Done**.

### What about "signing services"?

There are websites that sell "certificates" so you can install apps without a computer at all. They cost money, they are not made by Apple, and Apple often blocks them ("revoked"), which makes your apps stop opening. **Ask a parent before paying for anything like that.** Ways A–C are free.

## 4. Let your iPhone open the app

**a) Trust your Apple ID as a developer** (needed for Ways A, B and C)

1. Open **Settings > General > VPN & Device Management**.
2. Under **Developer App**, tap your Apple ID email.
3. Tap **Trust "…your email…"**, then **Trust** again.

**b) Turn on Developer Mode** (iOS 16 or newer)

1. Open **Settings > Privacy & Security**.
2. Scroll all the way down and tap **Developer Mode**. (It only shows up after you've sideloaded an app.)
3. Switch it **on** and tap **Restart**.
4. After the restart, tap **Turn On** in the popup and enter your passcode.

## 5. Open the app once (this makes its folder)

Open **Sonic 3 A.I.R.** from your Home Screen. Because there's no ROM yet, it shows a message called **"ROM needed"**. **Leave it open** (or tap **Close app**, that's fine too).

Opening it once creates the app's folder with a `README.txt`, a `log.txt` and a `mods` folder inside, so it now shows up in the **Files** app as **On My iPhone > Sonic 3 A.I.R.** (on iPad: **On My iPad > Sonic 3 A.I.R.**).

## 6. Get your ROM from Steam and copy it to the iPhone

### Where the ROM comes from

You need the Steam version of **Sonic 3 & Knuckles**, which is part of **SEGA Mega Drive & Genesis Classics** on Steam.

1. On the computer, open **Steam > Library**.
2. Right-click **Sonic 3 & Knuckles** (or **SEGA Mega Drive & Genesis Classics**) > **Manage** > **Browse local files**. (If it isn't installed yet, install it first.)
3. Open the folder **`uncompressed ROMs`**.
4. In there is **`Sonic_Knuckles_wSonic3.bin`** (about **4 MB**). That's the one!

> ❌ **Sonic Origins does NOT have this file.** It has to be the Mega Drive & Genesis Classics / "Sonic 3 & Knuckles" Steam version.
> Other files in that folder (like `Sonic3_...` or `SonicKnuckles_...`) are the wrong ones.

### Copy it into the app's folder

The file has to end up **directly in** **Files > On My iPhone > Sonic 3 A.I.R.** (not inside `mods` or another folder). Pick the easiest way:

- **iCloud Drive:** upload the file to iCloud Drive (for example at <https://icloud.com> on the PC). On your iPhone, open **Files**, find it in **iCloud Drive**, press and hold it, tap **Copy**, go to **On My iPhone > Sonic 3 A.I.R.**, press and hold an empty spot, tap **Paste**.
- **Cable + iTunes (Windows):** plug in the iPhone, open iTunes, click the little phone icon, then **File Sharing**. Click **Sonic 3 A.I.R.** and drag the file into its documents box.
- **Email / chat to yourself:** send the file to yourself, open it on the iPhone, tap **Share > Save to Files**, and pick **On My iPhone > Sonic 3 A.I.R.**

**Check the name:** it should be **`Sonic_Knuckles_wSonic3.bin`**. If the name ended up a bit different (like all lowercase), the app fixes it by itself. If it's a `.zip`, tap it in Files to unzip it first.

## 7. Play!

Go back to the app and tap **Check again** (or open the app again). The game should start! The very first start takes a little longer, because the game gets its scripts ready.

- **Touch controls** appear on the screen. You can change them in **Options**.
- **Controllers:** Bluetooth controllers (Xbox, PlayStation, MFi, Switch Pro) work too. Connect them in **Settings > Bluetooth** first.
- **Sound:** the game plays sound even when the silent switch (or Silent Mode) is on, like video apps do. Use the volume buttons to make it quieter. Music from other apps pauses while the game plays. If you hear nothing, turn the volume up and check that no Bluetooth headphones are connected.
- To leave the game, swipe up from the bottom edge **twice** (the first swipe is ignored, so you don't leave by accident).

Your **settings and saves** are kept in the same **Sonic 3 A.I.R.** folder.

## 8. The 7-day limit (free Apple ID)

Apps installed with a free Apple ID **stop opening after 7 days** until you "refresh" them:

- **SideStore:** open SideStore and tap **Refresh All** (no computer needed). It's a good habit to do this every few days.
- **AltStore:** have AltServer running on the computer on the same Wi-Fi, then tap **Refresh All** in AltStore.
- **Sideloadly:** plug in the iPhone and install `Sonic3AIR-iOS.ipa` again with the **same Apple ID**.

Refreshing or reinstalling with the **same Apple ID** keeps your ROM, saves and mods. Deleting the app from the Home Screen **deletes its folder too**, so copy your saves somewhere safe first. A free Apple ID can only have **3 sideloaded apps** at once.

---

## 9. Mods (optional)

1. Download a Sonic 3 A.I.R. mod (for example from GameBanana). It's usually a `.zip`.
2. Copy the `.zip` (or the unzipped mod folder) into **Files > On My iPhone > Sonic 3 A.I.R. > mods**.
   - A zip works as it is, you don't have to unzip it. If you do unzip it, make sure the folder that has the `mod.json` inside ends up in `mods` (not a folder inside a folder inside a folder).
3. Open the game and go to **Mods** in the main menu, then turn the mod on.
4. If a mod makes the game act weird or crash, turn it off again in the Mods menu (or move it out of the `mods` folder).

---

## Troubleshooting

**"ROM needed" message keeps coming back**
The ROM isn't in the right place. Go to **Files > On My iPhone > Sonic 3 A.I.R.** and check that `Sonic_Knuckles_wSonic3.bin` is right there (not in `mods`, not in Downloads, not still a `.zip`). It must be about 4 MB.

**"The game ROM could not be loaded!" message**
The file is there, but it's not the right ROM or it's damaged (for example the copy didn't finish). Copy it again from the `uncompressed ROMs` folder. Sonic 3 alone or Sonic & Knuckles alone won't work; it has to be the combined `Sonic_Knuckles_wSonic3.bin`.

**The app closes right away**
- Did you trust your Apple ID and turn on Developer Mode (step 4)?
- Has it been 7 days? Refresh the app (step 8).
- Look at `log.txt` (see below). If it says `*** CRASH ***`, the lines just above it show where it stopped.

**Black screen or the game looks wrong**
Wait 10–20 seconds (the first start is slow). If it stays black, close the app completely (swipe it away in the app switcher) and open it again. If the picture looks broken, try **Options > Display > Renderer** and pick a different one. Then send `log.txt`.

**The Sonic 3 A.I.R. folder isn't in the Files app**
Open the game once first (step 5), then close and reopen the Files app.

**The app won't open after a week**
That's the 7-day limit, see step 8.

### `log.txt`: send this if something goes wrong

Every time the app starts, it writes **`log.txt`** into **Files > On My iPhone > Sonic 3 A.I.R.** The one from the time before is kept as **`log-previous.txt`**, and the game engine writes its own **`logfile.txt`** there too. They say which iPhone and iOS you have, whether the ROM was found, and any errors.

To share it: press and hold `log.txt` > **Share**, and attach it when you ask for help (for example in a GitHub issue on this project). If the app crashed, send **`log-previous.txt`** from right after the crash too (or don't open the app again before you copy `log.txt`).

---

*Sonic 3 A.I.R. is a non-profit fan project by Eukaryot and is not affiliated with SEGA. Sonic the Hedgehog is owned by SEGA. Please only use a ROM from a copy of the game that you own.*
