GAME DEV STORY (ゲーム発展途上国) SETUP: ENGLISH PATCH
PLEASE READ THIS FILE FIRST

ゲーム発展途上国 is a small Japanese freeware game from 1996 where you run your own game company, and
sadly its installer only came in Japanese. This patch translates the SETUP (the installer) into
English, where every window and message of the installer now shows up in English. Not only that,
this is only the setup folder, not the game itself, so the game still needs its own patch. Before
you start, please read this file until the end, because it will save you from most of the
problems that could happen.

Why does this matter even if you don't care about this game? This same setup is the one that
installs the Visual Basic 4.0 runtime on your computer. It puts VB40032.DLL, VB4JP32.DLL and
COMDLG32.OCX (already registered) into the Windows system folder, and these are the exact files
that the Kairosoft bookstore games ask for. So after you run this setup once, the "missing
VB40032.DLL" and "COMDLG32.OCX" errors of the other games should be gone.


=====================================================================
WHAT YOU NEED
=====================================================================

You need your own copy of the original setup folder from the official Kairosoft page
https://kairosoft.net/game/pc/gamedev.html , the one that has SETUP.EXE, SETUP.LST, SETUP132.EX_,
and ST4UNST.EX_ inside (together with many other files with a "_" at the end of the name). Those
files are compressed, so don't rename them or try to open them yourself. If the download is a
self-extracting file, run it first and press OK on the extract screen, so you have a normal folder
with SETUP.EXE in it. This patch does not include the game or the setup itself, it only includes
the English text, so no setup folder means nothing to patch.


=====================================================================
HOW TO USE (STEP BY STEP)
=====================================================================

Step 1. Extract this zip file first. Right-click the zip and choose "Extract All". Don't
        run anything from inside the zip, because it will not work properly from there.

Step 2. Open the setup folder of the game, the one with SETUP.EXE inside.

Step 3. Copy Apply_English_Patch.exe into that folder, right next to SETUP.EXE.

Step 4. Double-click Apply_English_Patch.exe. Windows or your antivirus might show a warning
        here, and that's normal for this kind of file. Read the warnings section below.

Step 5. A message box will show up. If it says "Done! The setup is now in English", you are
        finished with the patch. Your Japanese originals are saved in a new folder named
        JP_original, so don't delete that folder.

Step 6. Now double-click SETUP.EXE like you always do, and install the game in English. The game
        goes to the folder Program Files\Develop, and the runtime files go to the Windows system
        folder. If Windows complains that it can't write the files, right-click SETUP.EXE and
        choose "Run as administrator". If the setup says it can't update system or shared files
        because they are in use, close your other programs and try again.

Want the Japanese setup back? Run the patcher again. It will tell you the setup is already
patched and ask if you want to restore the originals, and you press Yes.

About the name: the setup now calls the game "Game Dev Story". If you want another name, open
SETUP.LST with Notepad and change the text after "Title=" (keep it on the same line). Do it only
after the patch, and after that the patcher will not recognise the folder anymore, so to go back
to Japanese just copy the files from the JP_original folder by hand.


=====================================================================
WARNINGS: PLEASE READ
=====================================================================

ANTIVIRUS AND WINDOWS WARNINGS
Apply_English_Patch.exe is a small program made by hand and it is not digitally signed, where
this is the reason some antivirus programs say it's suspicious. Not only that, Windows may
show a blue screen saying "Windows protected your PC". If you trust this download, click
"More info" and then "Run anyway". The patcher only reads and writes the four setup files
inside its own folder, and the source code is included in the "source" folder, so you can check
it yourself. Sadly there is no IPS file for this patch (see below), so if your antivirus deletes
the patcher you will need to allow it, or build it yourself from the source. That's my advice,
but the decision is yours.

WHY THERE IS NO IPS FILE THIS TIME
Two of the four setup files (SETUP132.EX_ and ST4UNST.EX_) are stored in Microsoft's old
compressed format. An IPS patch can't change a compressed file, so the patcher expands them,
changes the text, and compresses them again. That's why only the program is provided.

IF THE ZIP WAS DOWNLOADED FROM THE INTERNET
Windows sometimes blocks files from downloaded zips. Right-click the zip, choose Properties,
and if you see an "Unblock" checkbox at the bottom, tick it and press OK, then extract again.

SETUP FOLDER CAN'T BE WRITTEN
If the setup folder is inside a protected place like Program Files, the patcher might say it
can't write the files. Copy the whole setup folder to your Desktop or Documents and try again
there, or right-click the patcher and choose "Run as administrator".

SHORT TEXT
The setup gives every message a fixed amount of space, and some of the spaces are really tiny,
a few are only two or three characters. Because of that a lot of the English is shortened, like
"Canc." for Cancel or "Check drive isn't write-protected.". If you find something that looks
wrong, you can see every line in translation/strings.csv.

ONLY THE ORIGINAL SETUP FILES
The patcher only accepts the original 1996 files, and it checks all four files before it
changes anything. If one of them is different, nothing is changed and you'll see which one.
  SETUP.EXE      71,680 bytes   CRC32 DF9E13B2
  SETUP.LST       7,892 bytes   CRC32 1BCCC604
  SETUP132.EX_   69,449 bytes   CRC32 5BF11149
  ST4UNST.EX_    37,155 bytes   CRC32 133CFC13
The patcher also writes every file to a temp name first, and if something goes wrong in the
middle it puts the originals back.


=====================================================================
IF AN ERROR MESSAGE SHOWS UP
=====================================================================

"... is not the expected original file, so nothing was changed"
One of your setup files is not the original 1996 file (it can be a different version, a damaged
download, or a file you changed). Nothing was changed. Get a fresh copy of the setup folder and
try again with that.

"Could not find or read ... in ..."
The patcher is not in the setup folder, or one of the four files is missing. Copy the patcher next
to SETUP.EXE and run it again.

"Could not write ..." or "Could not write the backup folder"
The folder is protected or one of the files is in use. Close the setup, move the setup folder to
your Desktop, and try again. Nothing was changed when this message shows up.

"The setup is already patched to English"
Good news, you already did it. Press No if you want to keep the English setup, or Yes if you
want to restore the Japanese originals from the JP_original folder.

"Could not replace ... The original files were put back"
Something stopped the patcher in the middle (for example the setup was running). Your files are
back to the originals, so close everything and try again.


=====================================================================
WHAT IS INSIDE THIS ZIP
=====================================================================

Apply_English_Patch.exe    The patcher.
translation/strings.csv    Every translated line of the setup, with its position and size limit.
source/                    The C code of the patcher and the script that makes its data. To build it:
                           i686-w64-mingw32-gcc -O2 -mwindows -static -o Apply_English_Patch.exe patcher.c szdd.c
README.txt                 This file.

The patch only contains the changed text, not the setup itself.

That's all from this README, thank you for coming all the way to this point, and have fun
running your game company.
