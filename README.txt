[README.txt](https://github.com/user-attachments/files/36858617/README.txt)
Game Dev Story (ゲーム発展途上国) - English Patch

This is an unofficial English fan translation for ゲーム発展途上国 (Game Dev Story), the old game company management sim made by Kairosoft back in 1996. You basically hire staffs, buy equipment, make games and consoles, do advertise, borrow money from the bank, and try your best not to go bankrupt.

There are two patches included here:
- Setup patch (GameDevStory_Setup_EnglishPatch.zip) - translates the installer (SETUP.EXE and its files)
- Game patch (GameDevStory_EnglishPatch.zip) - translates the actual game (Develop.exe)

You can grab both zips over on the Releases page. I went with the name "Game Dev Story" for this project so people recognize it, though the literal Japanese title is closer to "Game Developing Country".

Note: This is just a fan project and not affiliated with Kairosoft at all. The patches only contain the changed text and patcher code, not the setup or the game itself. You will need to get your own copy of the free original game directly from Kairosoft's website: https://kairosoft.net/game/pc/gamedev.html

Quick start

Make sure you apply the patches in this exact order:

1. Download the original game package from Kairosoft's page and extract it somewhere, so you end up with a folder containing SETUP.EXE.
2. Setup patch: copy Apply_English_Patch.exe from GameDevStory_Setup_EnglishPatch.zip into that folder and run it. After that, run SETUP.EXE to install the game in English. Doing this also installs the runtime files the game needs (more on that below).
3. Game patch: copy Apply_English_Patch.exe from GameDevStory_EnglishPatch.zip into your newly installed game folder (right next to Develop.exe) and run it.
4. Launch Develop.exe and play.

Keep in mind that both patchers share the same filename, Apply_English_Patch.exe. Always make sure you are using the one from the matching zip and running it inside the right folder (the setup folder for the setup patch, and the installed game folder for the game patch). Both tools will refuse to touch files that are not the expected originals anyway.

If you installed the game some other way, you can use the game patch on its own without the setup patch, provided the Visual Basic 4.0 runtime is already on your system.

If Windows complains that it cannot write files, right-click the patcher and hit Run as administrator, or just move the folder over to your Desktop first.

Requirements: Visual Basic 4.0 runtime

Since this is a Visual Basic 4.0 program, it relies on VB40032.DLL, VB4JP32.DLL, and COMDLG32.OCX (registered). Looking at the installer's file list (SETUP.LST), the official setup drops all of these straight into your Windows system folder. Because of that, running the setup once is also the easiest fix for "missing VB40032.DLL" and COMDLG32.OCX errors in other old Kairosoft VB4 games like The Used Bookstore.

Setup patch details

This translates pretty much every dialog, message, button, and prompt in both the setup program and the uninstaller, along with the application title. Out of 300 text slots, 298 are translated (the other 2 are font names that have to stay untouched).

Files modified:
- SETUP.EXE: bootstrapper messages (84 slots changed)
- SETUP132.EX_: main setup program, compressed (160 slots changed)
- ST4UNST.EX_: uninstaller messages and dialogs, compressed (53 slots changed)
- SETUP.LST: list file for application title (1 slot changed)

Expected original file info:
- SETUP.EXE | 71,680 bytes | CRC32: DF9E13B2
- SETUP.LST | 7,892 bytes | CRC32: 1BCCC604
- SETUP132.EX_ | 69,449 bytes | CRC32: 5BF11149
- ST4UNST.EX_ | 37,155 bytes | CRC32: 133CFC13

Safety checks:
- All four files get checked for exact size and CRC32 before anything gets touched. If even one file does not match the original, the patcher stops immediately and tells you which file is wrong.
- Changes are written to temporary files first, so if something crashes halfway through, your originals get put right back.
- Your Japanese originals are backed up inside a JP_original folder and are never overwritten. If you want to revert back to Japanese, just run the patcher again on the patched folder.

Why no IPS file for the setup?
SETUP132.EX_ and ST4UNST.EX_ use Microsoft's old SZDD compression (COMPRESS.EXE), which standard IPS patches cannot handle. To get around this, the patcher decompresses those two files, swaps the text in place, and recompresses them. I verified the compressor output against an independent decoder (msexpand from mscompress/libmspack).

Game patch details

This translates the text inside Develop.exe: menus, dialogs, genres, console names, staff names, game titles, company names, reviews, news tickers, employee thoughts, hiring and bank prompts, and file dialogs. In total, 1,154 text slots are translated, leaving out 25 slots that are just font names.

Develop.exe info:
- Original size: 1,190,912 bytes
- Original CRC32: C3D7844A
- Patched CRC32: CC287CF0

The size and checksum match the executable unpacked from the official setup. The patcher backs up your Japanese original as Develop_JP_original.EXE, and running it a second time will restore it.

Alternative IPS file: If your antivirus flags or blocks the patcher executable, you can apply Develop.ips directly to a clean Develop.exe using Flips or Lunar IPS. Make sure you keep a backup first, since IPS patchers will not warn you if you feed them the wrong file version.

Known quirks and limitations

- Shortened names: The game only gives 3 to 10 characters for game titles, company names, and employee names, so a lot of them had to be abbreviated or tweaked (like SupTenn for Super Tennis, FamArcade for Family Arcade, and shorter first names for staff).
- Japanese number units remain: Money still displays with 万 (10,000), 億 (100,000,000), and 兆 (1,000,000,000,000). Each unit only takes up a single character slot, so there is no room to fit English words there. For example, 3億5000万 means 350,000,000.
- Untranslated bits: HELP.HLP (the old Windows Help file) and in-game graphics like the title screen are still in Japanese.
- Save compatibility: Because some strings that the game saves and checks inside save files were translated, saves probably will not transfer cleanly between the Japanese and English versions. Better to just start a fresh game after patching.
- Long padded texts like news articles were adapted roughly to fit the available space.

How it works under the hood

Both programs are Visual Basic 4.0 / Windows executables with text stored inside fixed-length slots (length-prefixed strings in Shift-JIS or UTF-16, plus Windows message tables). Every string gets replaced in place while keeping its exact original byte length, meaning file structure, offsets, and overall file sizes never change. Text is either padded with spaces or trimmed down to fit, while placeholders (like |1 and |2) and menu shortcuts (&) stay intact. Some slots are tiny, so you will see abbreviations here and there (such as Canc. for Cancel in the setup). You can look through all the text tables in the translation/strings.csv files.

Testing and verification

- Setup patch: Output matches a reference build byte-for-byte. Restoring brings back the exact original files. Changing even a single byte in any input file makes the patcher abort without touching anything. The recompressed files also unpack cleanly using an independent decoder, and an install log from a real Windows setup (ST4UNST.LOG) confirmed the English installer text works properly.
- Game patch: Running it on the real Develop.exe patches 1,154 strings with 0 skipped and 0 truncated. Only the text slots are altered (14,044 bytes total), while file size and length prefixes stay untouched. Running the patcher with everything set back to the original Japanese text reproduces the exact original binary byte-for-byte. The IPS file was also tested separately and produces the exact same output.
- Both patchers were tested against fresh patching, re-running, restoring, modified inputs, and wrong files.

I have not checked every single screen in-game yet to verify the layout. If you spot text that gets cut off, looks wrong, or is still showing up in Japanese, please open an issue on GitHub (a screenshot helps a lot).

Troubleshooting

"VB40032.DLL is missing" (or similar DLL errors)
This error comes from the game itself, not the patch. Running the official setup usually fixes this by installing the runtime. If you still need it, grab a 32-bit copy of vb40032.dll, drop it into the same folder as Develop.exe, scan it with your antivirus, and make sure you only download the DLL file itself.

"Can't load (or register) custom control: COMDLG32.OCX"
The Save and Load windows rely on this old control. Again, the official setup installs and registers it automatically. If doing it manually, copy a 32-bit comdlg32.ocx into C:\Windows\SysWOW64 (on 64-bit Windows) or C:\Windows\System32 (on 32-bit Windows), then register it from an administrator command prompt:

regsvr32 C:\Windows\System32\comdlg32.ocx (for 32-bit Windows)
regsvr32 C:\Windows\SysWOW64\comdlg32.ocx (for 64-bit Windows)

"... is not the expected original file" / "... is not the expected version"
One of the files in your folder is not the original 1996 file (could be a different release, a corrupted download, or an already modified file). Nothing was changed, so just grab a clean copy and try again.

"Could not write ..."
Your folder might be read-only/protected, or one of the files is currently open. Close the game or setup, move the folder to your Desktop, or run the patcher as administrator.

Garbled text (boxes or question marks)
This should not happen with the English text, but if it does, try running the game through Locale Emulator or switch "Language for non-Unicode programs" to Japanese in your Windows Region settings.

Repository layout

setup/
  source/        patcher.c, szdd.c, szdd.h, patch_data.h, gen_setup_patch.py, szdd.py
  translation/   strings.csv
game/
  source/        patch.c, patch_data.h, gen_patch_data.py
  translation/   strings.csv
  Develop.ips

Pre-built binaries and ready-to-use zip files are over in Releases.

Building from source

You will need a MinGW-w64 cross compiler (or any standard C compiler if you just want a native test build):

Setup patcher:
cd setup/source
i686-w64-mingw32-gcc -O2 -mwindows -static -o Apply_English_Patch.exe patcher.c szdd.c

Game patcher:
cd ../../game/source
i686-w64-mingw32-gcc -O2 -mwindows -static -o Apply_English_Patch.exe patch.c

For native test builds on Linux, run gcc -O2 -o patch_test patcher.c szdd.c (for setup) or gcc -O2 -o patch_test patch.c (for game), then execute ./patch_test <folder> (add restore at the end to revert).

gen_setup_patch.py and gen_patch_data.py are used to regenerate patch_data.h (plus Develop.ips for the game) from an original and patched pair of files.

Contributing

Translation fixes are always welcome. Feel free to open an issue or submit a pull request editing the corresponding translation/strings.csv file. Just make sure every string stays within its max_chars limit (UTF-16 rows count characters, Shift-JIS rows count bytes), and leave placeholders (|1, |2) and menu accelerators (&) intact.

Credits and disclaimer

ゲーム発展途上国 and its installer are copyright Kairosoft. This is an unofficial, non-commercial fan translation made for preservation and accessibility. No original game or installer files are included in this repository.
