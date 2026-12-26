GAME DEV STORY (ゲーム発展途上国): ENGLISH PATCH
PLEASE READ THIS FILE FIRST

ゲーム発展途上国 is a small Japanese freeware game from 1996 where you run your own game company,
and sadly the game only came in Japanese. In this one you hire staff, buy equipment, develop
games and consoles, advertise, borrow money from the bank, and try not to go bankrupt. This patch
changes that, where the text in the game now shows up in English while the gameplay stays exactly
the same. I decided the English name myself, and it is "Game Dev Story". Before you start, please
read this file until the end, because it will save you from most of the problems that could happen.


=====================================================================
WHAT YOU NEED
=====================================================================

You need your own copy of the game already installed, the one with Develop.exe inside (the
default folder is Program Files\Develop, or the folder you picked when you ran the setup). The game
comes from the official Kairosoft page https://kairosoft.net/game/pc/gamedev.html , and you can
install it with the English setup patch that I made before (GameDev Story Setup English Patch), or
with the Japanese setup if you prefer. This patch does not include the game itself, it only
includes the English text, so no game folder means nothing to patch.

IMPORTANT: THE GAME STILL NEEDS THE VISUAL BASIC RUNTIME
The game is a Visual Basic 4.0 program, so it needs VB40032.DLL, VB4JP32.DLL and COMDLG32.OCX.
The good news is that the official setup of this game installs all of them for you (and registers
COMDLG32.OCX), so if you installed the game with its setup you should already have them. If there
was error need Vb40032 or any other file when you tried opening it, it means you need to download
it and place it in the same folder of the game, and it's explained in the error section below.


=====================================================================
METHOD 1: THE EASY WAY (Apply_English_Patch.exe)
=====================================================================

Step 1. Extract this zip file first. Right-click the zip and choose "Extract All". Don't
        run anything from inside the zip, because it will not work properly from there.

Step 2. Open your game folder, the one with Develop.exe. Make sure the game starts before you
        patch it, so you know the runtime files are fine.

Step 3. Close the game if it is running. If the game is still open, the patcher can't write
        the file.

Step 4. Copy Apply_English_Patch.exe into the game folder, right next to Develop.exe.

Step 5. Double-click Apply_English_Patch.exe. Windows or your antivirus might show a warning
        here, and that's normal for this kind of file. Read the warnings section below.

Step 6. A message box will show up. If it says "Done! The game is now in English", you are
        finished. Your original Japanese Develop.exe is saved as Develop_JP_original.EXE, so don't
        delete that file.

Step 7. Start Develop.exe like you always do. If the game shows an error about a missing file,
        or the text looks broken, read the error section below.

Want the Japanese version back? Run the patcher again. It will tell you the game is already
patched and ask if you want to restore the original, and you press Yes.


=====================================================================
METHOD 2: USING THE IPS FILE (Develop.ips)
=====================================================================

An IPS file is a standard patch file. It does not run by itself, so you need a small tool
that applies it, such as Lunar IPS or Flips (search for the name online and get it from the
official page of the tool). Use this method if your antivirus keeps blocking the patcher.

Step 1. Make a copy of your original Develop.exe and keep it somewhere safe. Some tools change
        the file directly, so this backup is important.

Step 2. Open your IPS tool and choose to apply a patch. The menu names are a little different
        in every tool, but it's usually something like "Apply IPS Patch" or "Apply Patch".

Step 3. Pick Develop.ips as the patch, then pick the ORIGINAL Develop.exe as the file to patch.
        Some tools will ask for a new file name, so you can save it as Develop_EN.exe.

Step 4. If you saved it with a new name, rename your original to something else and rename
        the patched file to Develop.exe, so it sits in the game folder.

Step 5. Start the game.

Don't forget that the IPS file only works on the original 1996 Develop.exe (1,190,912 bytes). On
any other version it will give you a broken game, and sadly the IPS tools usually will not
warn you about it. The easy method above does warn you, which is why I recommend it first.


=====================================================================
WARNINGS: PLEASE READ
=====================================================================

ANTIVIRUS AND WINDOWS WARNINGS
Apply_English_Patch.exe is a small program made by hand and it is not digitally signed, where
this is the reason some antivirus programs say it's suspicious. Not only that, Windows may
show a blue screen saying "Windows protected your PC". If you trust this download, click
"More info" and then "Run anyway". The patcher only reads and writes Develop.exe inside its own
folder, and the source code is included in the "source" folder, so you can check it yourself.
If your antivirus deletes the file or you don't feel comfortable, just use Method 2 with
Develop.ips instead. That's my advice, but the decision is yours.

IF THE ZIP WAS DOWNLOADED FROM THE INTERNET
Windows sometimes blocks files from downloaded zips. Right-click the zip, choose Properties,
and if you see an "Unblock" checkbox at the bottom, tick it and press OK, then extract again.

GAME FOLDER CAN'T BE WRITTEN
If the game is inside a protected place like Program Files, the patcher might say it can't
write the file. Copy the whole game folder to your Desktop or Documents and try again there,
or right-click the patcher and choose "Run as administrator".

SHORT TEXT
The game gives every text a fixed amount of space, and a lot of the spaces are really tiny, the
names of games, companies and staff only have 3 to 10 characters. Because of that a lot of the
English is shortened or made up to fit, like "SupTenn" for Super Tennis, "FamArcade" for Family
Arcade, and the staff names are only short first names. If you find something that looks wrong,
you can see every line in translation/strings.csv.

THE NUMBERS KEEP SOME JAPANESE
The money is shown with the Japanese number units, and each of them only has room for one
character, so there is no English letter that can replace them. I left them as they are, and
you only need to learn three of them:
  万 = 10,000        億 = 100,000,000        兆 = 1,000,000,000,000
For example 3億5000万 is 350,000,000.

NOT TRANSLATED YET
The Help window (HELP.HLP) and the pictures of the game, like the title screen, are still in
Japanese. This patch only changes the text inside Develop.exe.

SAVE FILES
The patch changes the names that the game writes and reads, so a save file made with the
Japanese version may not load in the English version, and the other way around. It's safer to
start a new game after patching.

ONLY THE ORIGINAL Develop.exe
The patcher only accepts the original 1996 Develop.exe (1,190,912 bytes, CRC32 C3D7844A). Any
other file is left untouched, and you'll see a message that explains why. Note that the
bookstore games are different games and have their own patches.


=====================================================================
IF AN ERROR MESSAGE SHOWS UP
=====================================================================

"VB40032.DLL is missing or else" (or something like "can't find VB40032.DLL or else")
This message comes from the game, not from the patch, and it happens when the game can't find
its Visual Basic runtime file. Here is what to do:
  1. The easy way is the official one, run the setup of this game (the link is at the top of
     this file), because it installs the runtime for you. The other way is to download it online.
     The website I recommend is https://www.dll-files.com/ , where you search for
     "vb40032.dll" and download it.
  2. Make sure you download the 32-bit version, because the game is a 32-bit program.
  3. Put vb40032.dll in the SAME folder as Develop.exe. Do not put it in the Windows or
     System32 folders.
  4. Scan the downloaded file with your antivirus before using it, and download only the DLL
     file itself. Don't install any "fixer" or "driver updater" program that those websites
     sometimes offer.
If the game still shows a similar message for another file (for example VB4JP32.DLL), do the
same steps for the name of that file.

"Can't load (or register) custom control: COMDLG32.OCX"
The game uses the old Windows "Common Dialog" control for its Save and Load windows, and this
file is not part of modern Windows. Without it the game closes right away. Here is what to do:
  1. Run the setup of the game, it installs and registers this file. Or download comdlg32.ocx
     (32-bit) from https://www.dll-files.com/ and scan it with your antivirus like before.
  2. Copy it to C:\Windows\SysWOW64 if your Windows is 64-bit, or to C:\Windows\System32 if your
     Windows is 32-bit.
  3. Open the Start menu, type "cmd", right-click "Command Prompt" and choose "Run as
     administrator", then type this and press Enter (use the second line if your Windows is
     64-bit):
        regsvr32 C:\Windows\System32\comdlg32.ocx
        C:\Windows\SysWOW64\regsvr32.exe C:\Windows\SysWOW64\comdlg32.ocx
     A small message saying it succeeded should show up. Then start the game again.

"This Develop.exe is not the expected version"
Your Develop.exe is not the original 1996 file, so the patcher refused to change it. Nothing was
changed. Get the original game again and try with that.

"Could not write Develop.exe" or "Could not write the backup file"
The game may still be running, or the folder is protected. Close the game, move the game
folder to your Desktop, and try again. Nothing was changed when this message shows up.

"Could not find or read Develop.exe"
The patcher is not in the game folder. Copy it next to Develop.exe and run it again.

"This game is already patched to English"
Good news, you already did it. Press No if you want to keep the English version, or Yes if
you want to restore the Japanese original from Develop_JP_original.EXE.

The text is broken, boxes, or question marks
This should not happen with the English text, but if it does, try running the game with
Locale Emulator, or change "Language for non-Unicode programs" to Japanese in the Windows
Region settings (Administrative tab), then restart your computer and try again.


=====================================================================
WHAT IS INSIDE THIS ZIP
=====================================================================

Apply_English_Patch.exe    The patcher (Method 1).
Develop.ips                The same patch as an IPS file (Method 2).
translation/strings.csv    Every translated line with its position and size limit.
source/                    The C code of the patcher. To build it again:
                           i686-w64-mingw32-gcc -O2 -mwindows -static -o Apply_English_Patch.exe patch.c
README.txt                 This file.

The patch only contains the changed bytes, not the game itself.

That's all from this README, thank you for coming all the way to this point, and have fun
running your game company.
