# Capture2Text

Capture2Text lets you OCR a part of the screen with a keyboard shortcut. The text is saved to the
clipboard, shown in a popup window, or both. It can also be translated, read aloud, and processed with AI.

This repository contains the Windows source code of Capture2Text **v4.7.0**: the original v4.6.3 plus the
AI feature described below. See [Credits](#credits) for the origin of the code. Ready-to-run packages are on
the [releases page](../../releases). The earlier macOS port, based on v4.6.2, is still available in the git
history.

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

## Building

Requirements:

- Windows and Visual C++
- Qt 5 with the Network, Widgets and TextToSpeech modules
- Tesseract 4.0.0 (final release, not a development version) and Leptonica 1.74.4 (with TIFF support)
- OpenSSL DLLs at run time, for the AI engines that use HTTPS

Pass the paths of your Tesseract and Leptonica to qmake. Without them, `Capture2Text.pro` uses the paths
of the original author (`E:\Dev\cpp\...`).

```bat
qmake Capture2Text.pro "DEPS_INCLUDEPATH=C:/deps/include/tesseract C:/deps/include/leptonica" "DEPS_LIBS=C:/deps/lib/tesseract40.lib C:/deps/lib/leptonica-1.74.4.lib"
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

To publish a release, set the version in `main.cpp` and push a tag with the same number, for example
`v4.7.0`. The workflow then builds, tests and publishes the package.

Adding `CONFIG+=console` builds the command line version, `Capture2Text_CLI`. It does not include the
AI feature.

The Tesseract language files (`*.traineddata`) belong in a `tessdata` folder next to the executable.

## Credits

- **Original program:** Capture2Text was created by Christopher Brochtrup, who holds the copyright to the
  original code. This repository uses the source code of v4.6.3 published at
  <https://sourceforge.net/projects/capture2text/>.
- **New additions:** the features added after v4.6.3, such as the AI text processing, were added by
  [@bahattab](https://github.com/bahattab). They are not part of the original project, and its author is
  not responsible for them.

## License

GNU General Public License, version 3 or later, the same license as the original project.
