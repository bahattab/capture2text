# Capture2Text

Capture2Text lets you OCR a part of the screen with a keyboard shortcut. The text is saved to the
clipboard, shown in a popup window, or both. It can also be translated, read aloud, and processed with AI.

Forked from cb4960 "[Capture2Text](https://sourceforge.net/projects/capture2text/)".

This repository contains the Windows source code of Capture2Text **v4.9.0**: the original v4.6.3 plus
automatic language detection, AI voices and the AI feature described below. See [Credits](#credits) for the origin of the code. Ready-to-run packages are on
the [releases page](../../releases). The earlier macOS port, based on v4.6.2, is still available in the git
history.

![How it works: select a part of the screen, OCR the selection, save the text to the clipboard](docs/images/Conceptual_Illustration.png)

## Features

- OCR of any part of the screen with a keyboard shortcut
- 106 OCR language files, including Arabic, Chinese, English, French, German, Japanese, Korean, Russian and Spanish
- Automatic capture of a line of text or a comic book speech bubble
- Translation with Google Translate
- Text-to-speech, with [AI voices](#speech) for 31 languages that work without a connection (new, not part of the
  original program)
- [Automatic detection of the OCR language](#ocr-language), also for sentences with words in another language (new,
  not part of the original program)
- [AI text processing](#ai-text-processing) (new, not part of the original program)
- Many options: shortcuts, colors, output, text replacements and more
- Graphical and command line versions
- No installation required

## Getting started

The original program supports Windows 7, 8, 8.1 and 10. The package of this repository is for 64-bit Windows.

1. Unzip the package.
2. Double-click `Capture2Text.exe`. The Capture2Text icon appears at the bottom right of the screen. If you do
   not see it, click the *Show hidden icons* arrow.

There is no installer or uninstaller. To remove Capture2Text, delete its folder.

### Additional OCR languages

The package of this repository already contains all the languages. To add a language to a smaller package:

1. Download the [language file](https://sourceforge.net/projects/capture2text/files/Dictionaries/).
2. Unzip it and move all its files to the `tessdata` folder.
3. Restart Capture2Text.

![The tessdata folder is next to Capture2Text.exe](docs/images/Tessdata_Folder.png)

## Capturing text

| Shortcut | Action |
| --- | --- |
| Windows + Q | Standard capture |
| Windows + R | Capture the last area again |
| Windows + E | Capture a line of text |
| Windows + W | Capture a line of text, starting at the mouse pointer |
| Windows + S | Capture a speech bubble |
| Windows + 1, 2, 3 | Switch to a quick-access language |
| Windows + O | Change the text orientation (Chinese and Japanese) |

### Standard capture

1. Move the mouse pointer to the top-left corner of the text.
2. Press Windows + Q.
3. Move the mouse to resize the blue capture box over the text. Hold down the right mouse button and drag to
   move the entire box.
4. Press Windows + Q again, left-click, or press Enter.

The text is placed in the clipboard and appears in a popup window. You can turn off either one.

![Capture box over the text](docs/images/Standard_OCR_Capture.png)

For Chinese and Japanese, you can set the text orientation to vertical, horizontal or auto. *Auto* uses
horizontal when the capture is more than twice as wide as it is high, and vertical otherwise. Capture2Text tries
to remove furigana from Japanese text.

### Text line capture

Move the mouse pointer on or near a line of text and press Windows + E. Capture2Text outlines the line that is
closest to the pointer and saves its text to the clipboard.

![Text line capture](docs/images/Text_Line_OCR_Capture.png)

### Forward text line capture

Move the mouse pointer on or near a character and press Windows + W. Capture2Text captures the line from that
character onwards.

![Forward text line capture](docs/images/Forward_Text_Line_OCR_Capture.png)

### Bubble capture

Move the mouse pointer to an empty part of a comic book speech or thought bubble, not on the text, and press
Windows + S. The bubble must be completely enclosed.

![Bubble capture](docs/images/Bubble_OCR_Capture.png)

### OCR language

Capture2Text detects the language of the text at each capture. You do not have to select it.

- The detection finds the script first, such as Latin, Arabic or Cyrillic. Then it uses the language detection of
  Windows to tell the languages of that script apart, such as English and French.
- Short text, with fewer than 15 letters, does not show which language of a script it is. Capture2Text then keeps
  the last language if it uses that script. The script of a single short word can also be wrong.
- English words in a sentence in another script, such as "Settings" in Arabic, Russian, Greek or Hebrew text, are
  read as English. So are Arabic, Hebrew, Russian and Greek words in an English sentence. A few of these words can
  still be wrong, above all short ones that look the same in both scripts, such as "OCR" in Russian text.
- Two languages with the same script in one capture, such as English and French, are read as one language.
- These languages have scripts that cannot be detected, so select them yourself: Amharic, Burmese, Central Khmer,
  Cherokee, Dzongkha, Georgian, Gujarati, Inuktitut, Lao, Odiya, Panjabi, Sinhala, Syriac, Tibetan and Tigrinya.

To use one language, with only English as the second one, right-click the tray icon, click *OCR Language* and select the language. This and the
quick-access shortcuts turn the detection off. Select *Automatic* to turn it on again. A wrong language gives
garbage characters. (The screenshot shows the original program, without *Automatic*.)

![OCR Language in the tray menu](docs/images/Tray_OCR_Language.png)

## Translation

1. Right-click the tray icon, select *Settings...* and then *Translate*.
2. Check *Append translation to clipboard*, *Show translation in popup window*, or both.
3. Select the language to translate to for each OCR language.

Translation requires Internet access. OCR languages without translation support are not in the list.

![Translate settings](docs/images/Settings_Translate.png)

![Translation in the popup window](docs/images/Translation_Popup.png)

## Settings

Right-click the tray icon and select *Settings...*. Hover over the label of an option to see an explanation. The
screenshots show the original program. This version also has an *AI* page, see
[AI text processing](#ai-text-processing).

![Tray menu](docs/images/Tray.png)

### Hotkeys

The key and modifiers of each shortcut. To turn off a shortcut, select *\<Unmapped\>*.

![Hotkeys settings](docs/images/Settings_Hotkeys.png)

### OCR 1

- **Current OCR Language**: the active OCR language, or *Automatic*. You can also select it in the tray menu.
- **Quick-Access Languages**: the languages of the Windows + 1, 2 and 3 shortcuts.
- **Whitelist**: the captured text contains only these characters.
- **Blacklist**: the captured text never contains these characters.
- **Text Orientation**: used only for Chinese and Japanese, see [Standard capture](#standard-capture).
- **Tesseract Config File**: for advanced users, a configuration file for the Tesseract OCR engine.
- **Trim capture**: trims the captured image to the text and adds a thin border. This makes the accuracy more
  consistent and may improve it.
- **Deskew capture**: tries to straighten slanted text.

![OCR 1 settings](docs/images/Settings_OCR1.png)

### OCR 2

Options of the text line, forward text line and bubble captures.

![OCR 2 settings](docs/images/Settings_OCR2.png)

### Capture Box

The colors of the capture box. To change the transparency, change *Alpha channel* in the color dialog.

![Capture Box settings](docs/images/Settings_Capture_Box.png)

### Preview

The position, colors and font of the preview. Uncheck *Show Preview Box* to turn it off.

![Preview settings](docs/images/Settings_Preview.png)

### Output

- **Save to clipboard**: saves the captured text to the clipboard.
- **Show popup window**: shows the captured text in a popup window.
- **Keep line breaks**: keeps the line breaks of the captured text.
- **Logging**: saves all captures to a file. The format can contain `${capture}`, `${translation}`,
  `${timestamp}`, `${linebreak}` and `${tab}`. The default is `${capture}${linebreak}`.
- **Call Executable**: for advanced users, starts a program after each capture. The command can contain
  `${capture}`, `${translation}` and `${timestamp}`, for example:

  ```bat
  C:\Anaconda3\python.exe "C:\Scripts\test.py" "${capture}" "${translation}"
  ```

![Output settings](docs/images/Settings_Output.png)

![Popup window](docs/images/Popup.png)

### Replace

Replaces the text on the left with the text on the right. Regular expressions are supported, and each OCR
language has its own replacements.

![Replace settings](docs/images/Settings_Replace.png)

### Speech

- **Enable Text-to-speech**: adds a *Say* button to the popup window, if a voice is selected.
- **Volume**: the volume for all languages.
- **OCR Language**: the language that the options below apply to.
- **Rate**, **Pitch** and **Voice**: the voice options. Voices that start with *AI* are described below. Select *\<Disabled\>* as the voice to turn off speech for
  this language only.
- **Preview**: plays the sample text.

#### AI voices

The ten AI voices, *AI - Female 1* to *AI - Male 5*, sound natural and run on your computer. They need no
connection, key or account, and your text is not sent anywhere.

- They speak Arabic, Bulgarian, Croatian, Czech, Danish, Dutch, English, Estonian, Finnish, French, German,
  Greek, Hindi, Hungarian, Indonesian, Italian, Japanese, Korean, Latvian, Lithuanian, Polish, Portuguese,
  Romanian, Russian, Slovak, Slovenian, Spanish, Swedish, Turkish, Ukrainian and Vietnamese. For other
  languages, use a Windows voice.
- Arabic does not need diacritics, and can contain English words.
- A language without a saved voice gets an AI voice. On a computer with fewer than 4 processor threads or 4 GB
  of memory, it gets a Windows voice if there is one. If you used an earlier version, select the AI voice yourself.
- The first sentence takes a few seconds, because the model is loaded. It uses several hundred megabytes of
  memory, and is freed after 5 minutes without speech.
- *Pitch* does not apply to these voices.
- You can delete the `speech` folder next to the program (400 MB) if you do not need them.

![Speech settings](docs/images/Settings_Speech.png)

![Say button in the popup window](docs/images/Popup_Speech.png)

## AI text processing

Captured text can be corrected, summarized, translated or rewritten by an AI engine.

### Engines

| Engine | API key | Notes |
| --- | --- | --- |
| [OpenAI](https://platform.openai.com/api-keys) | Required | |
| [Anthropic (Claude)](https://platform.claude.com/settings/keys) | Required | |
| [OpenRouter](https://openrouter.ai/keys) | Required | Gives access to the models of many providers |
| [Ollama](https://ollama.com) | Not needed | Runs on your computer, `http://127.0.0.1:11434` |
| [GPT4All](https://www.nomic.ai/gpt4all) | Not needed | Runs on your computer, `http://127.0.0.1:4891`. Turn on *Settings > Application > Advanced > Enable Local API Server* in GPT4All |

### Setup

1. Right-click the tray icon and select *Settings...*, then *AI*.
2. On the *Engine* tab, select an engine. The *Visit* button opens the page where you can get an API key
   or the software.
3. Enter your API key, if the engine needs one.
4. Click *Refresh*. This tests the connection and lists the available models.
5. Click *OK*.

### Usage

1. Turn on *Show Popup Window* in the tray menu and capture some text.
2. In the popup window, select a preset and click *Run AI*. To process only a part of the text, select
   that part first. Click *Cancel* to stop waiting.
3. *Copy result* copies the result to the clipboard. *Use result* replaces the captured text with it
   (undo with Ctrl+Z).

### Custom presets

The *Custom presets* tab contains 20 ready-made presets, such as *Correct grammar*, *Summarize* and
*Translate to Arabic*. You can add, edit and delete presets, or go back to the original ones with
*Reset to defaults*.

A preset has a label and an instruction ("prompt"). Under *Advanced* you can also set its model. *Auto* uses:

| Engine | Model used for *Auto* |
| --- | --- |
| OpenAI | `chat-latest` |
| Anthropic | The newest Opus model that is available to your API key |
| OpenRouter | `openrouter/auto`, which selects a model for each request |
| Ollama, GPT4All | The first model in the list |

A preset with its own model only works with engines that offer that model.

### Custom instructions

On the *Custom instructions* tab you can describe yourself and how you would like the engine to respond.
Both texts are sent with every AI request.

### Privacy and cost

- Text is sent only when you click *Run AI*. It goes to the selected engine, together with the
  instruction of the preset and your custom instructions. With Ollama and GPT4All it stays on your
  computer, unless you use a model that is hosted elsewhere.
- API providers may charge you for each request.
- API keys are stored in the settings file, encrypted for your Windows user account. If you copy the
  settings to another computer or user account, you have to enter the keys again.

### Troubleshooting

- **"OpenSSL libraries are missing"**: put the OpenSSL DLLs that match your Qt version next to
  `Capture2Text.exe`. The message shows the required version.
- **Timeouts**: models that run on your own computer can be slow. Increase *Timeout* on the *Engine* tab.
- **Other server address**: set `BaseUrl` for the engine in the settings file (`Capture2Text.ini`), for example:

  ```ini
  [AI]
  Ollama\BaseUrl=http://192.168.1.10:11434/v1
  ```

## Command line

`Capture2Text_CLI.exe` reads text from image files or a part of the screen:

```bat
Capture2Text_CLI.exe --screen-rect "400 200 600 300"
Capture2Text_CLI.exe --vertical -l "Chinese - Simplified" -i img1.png
Capture2Text_CLI.exe -i img1.png -i img2.jpg -o result.txt
Capture2Text_CLI.exe -l Japanese -f "C:\Temp\image_files.txt"
Capture2Text_CLI.exe --show-languages
```

| Option | Description |
| --- | --- |
| `-?`, `-h`, `--help` | Show the help |
| `-v`, `--version` | Show the version |
| `-i`, `--image <file>` | Image file to read. Can be used several times |
| `-f`, `--images-file <file>` | File with the paths of the image files, one per line |
| `-s`, `--screen-rect <"x1 y1 x2 y2">` | Part of the screen to read |
| `-l`, `--language <language>` | OCR language, case-sensitive. The default is `English`. `Automatic` detects the language |
| `-w`, `--show-languages` | Show the installed languages |
| `-t`, `--vertical` | The text is vertical |
| `-b`, `--line-breaks` | Keep the line breaks |
| `-o`, `--output-file <file>` | Write the text to this file instead of the console |
| `--output-file-append` | Append to the output file |
| `--output-format <format>` | Can contain `${capture}`, `${linebreak}`, `${tab}`, `${timestamp}`, `${file}` and `${language}`. The default is `${capture}${linebreak}` |
| `--clipboard` | Copy the text to the clipboard |
| `--whitelist <characters>` | Recognize only these characters |
| `--blacklist <characters>` | Never recognize these characters |
| `--trim-capture` | Trim the image to the text and add a thin border |
| `--deskew` | Try to straighten slanted text |
| `--scale-factor <factor>` | Scale factor for the image, 0.71 to 5.0. The default is 3.5 |
| `--tess-config-file <file>` | Tesseract configuration file |
| `-d`, `--debug` | Save the captured and processed images |
| `--debug-timestamp` | Add a timestamp to the names of these images |

`Capture2Text.exe` has the option `--portable`. It keeps the settings file next to the program instead of in
`%appdata%\Capture2Text`.

## Questions and problems

- **The text is garbage**: select the correct OCR language instead of *Automatic*.
- **A language is not in the menu**: see [Additional OCR languages](#additional-ocr-languages).
- **The tray icon is not visible**: click the *Show hidden icons* arrow. Right-click the icon to open the menu.
- **Nothing works**: check that you have unzipped the package and that your antivirus software does not block
  Capture2Text. Then restart the computer.
- **Restore the default settings**: exit Capture2Text and delete the settings file in `%appdata%\Capture2Text`.

## Building

Requirements:

- Windows and Visual C++
- Qt 5 with the Network, Widgets and TextToSpeech modules
- Tesseract 4.0.0 (final release, not a development version) and Leptonica 1.74.4 (with TIFF support)
- OpenSSL DLLs at run time, for the AI engines that use HTTPS
- The headers of ONNX Runtime 1.32 for the AI voices, and at run time `onnxruntime.dll` and the `speech` folder
  next to the program. `.github/download-speech.ps1` downloads them.

Pass the paths of your Tesseract and Leptonica to qmake. Without them, `Capture2Text.pro` uses the paths
of the original author (`E:\Dev\cpp\...`).

```bat
qmake Capture2Text.pro "DEPS_INCLUDEPATH=C:/deps/include/tesseract C:/deps/include/leptonica" "DEPS_LIBS=C:/deps/lib/tesseract40.lib C:/deps/lib/leptonica-1.74.4.lib" "ONNX_INCLUDEPATH=C:/deps/include/onnxruntime"
nmake release
```

The [*Windows build*](../../actions/workflows/windows.yml) workflow does all of this on GitHub: it compiles
the libraries (`.github/build-deps.ps1`), builds and tests the program, and offers a ready-to-run 64-bit
package, `Capture2Text-win64`, for download on the page of each run. The package contains all languages of
the [SourceForge project](https://sourceforge.net/projects/capture2text/files/Dictionaries/). For
99 of the 106, it has the newer files of the Tesseract project instead, because they are more accurate. You
can delete the files that you do not need from its `tessdata` folder.

Average share of wrong characters in 90 languages, measured with Tesseract 4.0.0 on two short, clean
computer-made images per language: 8.4% with the SourceForge files, 1.3% with the newer files. Expect more
errors in small, blurred or decorative text. No OCR program reads every text without errors.

To publish a release, set a new version in `main.cpp` on `master`. Then open
[*Windows build*](../../actions/workflows/windows.yml), click *Run workflow*, check *Publish a release* and
click *Run workflow*. The workflow builds and tests the package, and publishes it with the tag. Do not create
the release on the releases page: releases of this repository cannot be changed, so the package could not be
added.

Adding `CONFIG+=console` builds the command line version, `Capture2Text_CLI`. It does not include the
AI feature.

The Tesseract language files (`*.traineddata`) belong in a `tessdata` folder next to the executable.
Automatic language detection also needs `osd.traineddata` there.

## Credits

- **Original program:** Capture2Text was created by Christopher Brochtrup (cb4960 on SourceForge), who holds the copyright to the
  original code. This repository uses the source code of v4.6.3 published at
  <https://sourceforge.net/projects/capture2text/>.
- **Documentation:** the screenshots in `docs/images` (except `Settings_Speech.png`), and the information about the original features, come from
  that page and from the [original website](https://capture2text.sourceforge.net/).
- **AI voices:** the speech model is [Supertonic 3](https://huggingface.co/Supertone/supertonic-3) by Supertone Inc.,
  under the OpenRAIL-M license, which restricts harmful uses. It runs with
  [ONNX Runtime](https://github.com/microsoft/onnxruntime) by Microsoft (MIT license).
- **New additions:** the features added after v4.6.3, such as the AI text processing, the automatic language
  detection, the reading of two languages and the AI voices, were added by
  [@bahattab](https://github.com/bahattab). They are not part of the original project, and its author is
  not responsible for them.

## License

GNU General Public License, version 3 or later, the same license as the original project.
