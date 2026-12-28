<p align="center"><img src="screenshots/logo.png" alt="RVC 2026 logo" width="96"></p>
<h1 align="center">RVC 2026</h1>
<p align="center">Open-source voice conversion and text-free timbre cloning: train a voice model on ten minutes of audio, convert recordings offline or change your voice live at 170 ms latency</p>
<p align="center"><b>RVC 2026 2.3.260718 — free download for Windows 10/11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-MIT-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-2.3.260718-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_rvc-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Retrieval-based-Voice-Conversion-WebUI, published at github.com/RVC-Project/Retrieval-based-Voice-Conversion-WebUI and usually shortened to RVC, is an open-source voice conversion framework with a Gradio WebUI. On 28 December 2026 the repository had 39,838 stars, 5,412 forks and 233 watchers, with the last push on that same day. The project was created on 27 March 2023, the current release tag is 2.3.260718 from 21 July 2026, and the source is MIT licensed.

The workflow is small by design: the README asks for at least ten minutes of low-noise speech, and the top1 retrieval step replaces the pitch-sensitive features of the input with features from the training set so the output does not drift back toward the source speaker. Everything runs locally on a single graphics card, and the official numbers say a model trains fine on modest hardware. AMD and Intel cards work through DirectML on Windows, with CPU as the fallback.

There are two front ends. webui.py serves the training and offline inference page on port 7865, where you slice a dataset, extract features, train a checkpoint, build the FAISS index, then convert a wav or a song with a chosen .pth model and .index file. realtime_gui.py, started by go-realtime_gui.bat, is a separate window for live voice changing: pick the input and output device, load a model, choose a pitch algorithm, and the project reports 170 ms end to end, or 90 ms with ASIO devices. The repository also now ships RVCRealtimeVST, a Windows x64 VST2/VST3 plug-in that runs the same inference in a worker process.

This branch targets Python 3.12 x64. The 27 December 2026 changelog moved training, offline conversion, real-time conversion and the VST plug-in onto AstraF0 for pitch extraction, with automatic CUDA or CPU selection, CUDA Graph acceleration for streaming, and a Numba-based CPU path. Vocal and accompaniment separation runs on PyMSS since the 23 July 2026 build, replacing UVR5. Below are the requirements, the Windows install route, screenshots, the CLI and a short FAQ.

## Screenshots

![RVC WebUI training and inference page in Chinese: model file picker, audio path field, pitch algorithm buttons for pm, harvest, crepe and rmvpe, index rate slider](screenshots/rvc-2026-2.jpg)

![RVC real-time voice changing window with VoiceMeeter WASAPI input and output devices, index rate slider, harvest, crepe, rmvpe and fcpe choices, and latency readouts](screenshots/rvc-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_rvc-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Top1 retrieval instead of plain conversion:** Inference replaces the source features with the nearest features from the training set instead of passing them straight through. The project says this is what stops timbre leakage, where the output starts sliding back toward the input speaker.
- **Training on about ten minutes of audio:** The README asks for at least ten minutes of clean speech. A dataset is sliced, feature extraction runs HuBERT plus pitch, the model trains, and the FAISS index is built from the WebUI or from the train.* modules on the command line.
- **Real-time voice changing:** go-realtime_gui.bat opens the live window: pick input and output devices, load a model, choose harvest, crepe, rmvpe or fcpe for pitch and adjust index rate and pitch shift. The project lists 170 ms end-to-end latency, or 90 ms over ASIO.
- **AstraF0 pitch extraction everywhere:** Since the 27 December 2026 build, training, offline conversion, streaming and the VST plug-in share assets/astraf0.pt. RVC picks CUDA or CPU by itself, and a Numba CPU implementation with up to four threads covers machines without usable CUDA, including DirectML.
- **PyMSS vocal separation:** The 23 July 2026 release replaced the UVR5 separation backend with PyMSS and MSST models. The separation step can be interrupted mid-run, and a cleaner vocal stem feeds better training data.
- **Model fusion:** The checkpoint tab can merge two trained models with weights of your choosing, which is the usual way to trade a bit of likeness for a bit of stability without retraining either voice.
- **VST2 and VST3 plug-in:** RVCRealtimeVST is a C++17 iPlug2 plug-in for Windows 10/11 x64 with mono, mono-to-stereo and stereo layouts. It launches the runtime's python.exe worker, moves audio over shared memory and Windows events, and was tested in 64-bit hosts such as Studio One.
- **Resumable training stages:** Feature extraction, model training and index building can be interrupted and resumed after a restart. Since the 27 December 2026 build a resumed run keeps its epoch count and checkpoint pairing intact.
- **Dataset tools in the box:** The WebUI includes audio slicing, Chinese ASR and text labelling for building a training set, plus PyMSS separation to strip accompaniment. In the 27 December 2026 build the separate RMVPE and FCPE weights were dropped to shrink the install.
- **Command line and headless mode:** python webui.py --noautoopen runs the interface without opening a browser, and python -m infer.cli converts a file with --model, --input, --output, --pitch and --index-rate. Training stages are separate -m modules with their own --help.
- **Hardware auto-detection:** The 18 July 2026 release made the WebUI detect the GPU and choose inference mode and precision itself, picks a free port automatically, refreshes the model list after saving a small model, and finds the matching index file when you select a voice.

## What's new in 2.3.260718

- **Top1 retrieval instead of plain conversion**
- **Training on about ten minutes of audio**
- **Real-time voice changing**
- **AstraF0 pitch extraction everywhere**

## How to install

1. Install Python 3.12 x64, then clone github.com/RVC-Project/Retrieval-based-Voice-Conversion-WebUI into a short ASCII folder such as C:\RVC and open a terminal there.
2. Create the environment: py -3.12 -m venv .venv, then .venv\Scripts\activate, then python -m pip install --upgrade pip setuptools wheel.
3. Install the Torch pair for your card. RTX 50 series: python -m pip install torch==2.7.1+cu128 torchaudio==2.7.1+cu128 --index-url https://download.pytorch.org/whl/cu128 --extra-index-url https://pypi.org/simple. Older NVIDIA cards use +cu118 and the whl/cu118 index.
4. Install the matching requirement list: python -m pip install -r requirments_cu128_py312.txt, requirments_cu118_py312.txt, or requirments_cpu_py312.txt for CPU, AMD and Intel DirectML. The files point at Chinese mirrors by default; swap only the index lines for pypi.org if you need official ones.
5. Check Torch before going further: python -c "import torch; print(torch.__version__, torch.version.cuda, torch.cuda.is_available())" should print the version, the CUDA build and True.
6. Put ffmpeg.exe and ffprobe.exe in the project root, then fetch the model files. hf download lj1995/VoiceConversionWebUI --include "hubert_base/*" --local-dir assets covers inference; add pretrained and pretrained_v2 for training and pymss_weights for separation. Download the AstraF0 0.1.0 checkpoint as assets/astraf0.pt, and unpack mute.zip into logs.
7. Start the interface with go-webui.bat or python webui.py. It opens on http://localhost:7865. Drop your files into assets/weights as .pth and assets/indices as .index, or train your own from the training tab.
8. For live work run go-realtime_gui.bat, choose the same device family for input and output, load a model, pick a pitch algorithm such as rmvpe or fcpe, and adjust the index rate. For scripted conversions use python -m infer.cli instead of the browser.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or newer, 64-bit; the branch targets Windows 10/11 x64 | Windows 11 24H2 x64 |
| Python | Python 3.12 x64 is required by this branch; the requirements files are named requirments_*_py312.txt | Python 3.12 from python.org, in a venv created with py -3.12 -m venv .venv |
| Git | Needed to clone the repository; release tags exist for 2.3.260718, 2.2.231006 and 2.1.230814 | Git for Windows 2.5x, or a release zip |
| FFmpeg | ffmpeg.exe and ffprobe.exe must sit in the project root on Windows and are not part of the Git tree | The two builds from the lj1995/VoiceConversionWebUI Hugging Face repository |
| Graphics card | NVIDIA CUDA 11.8 or 12.8 depending on the card; AMD and Intel use DirectML on Windows; CPU works but is slow | NVIDIA GPU with 6 GB VRAM or more; RTX 50 series needs the CUDA 12.8 pair |
| PyTorch | The two-stage install pins torch 2.7.1 with torchaudio 2.7.1, in cu118 or cu128 builds | torch 2.7.1+cu128 for RTX 50 series, torch 2.7.1+cu118 for older NVIDIA cards |
| Memory (RAM) | 8 GB covers inference and small training runs | 16 GB or more for dataset slicing, PyMSS separation and training |
| Disk Space | About 6 GB for the venv with CUDA Torch, plus several GB of model files and datasets | 20 GB free on an SSD; datasets and checkpoints grow fast |
| Model files | hubert_base, pretrained and pretrained_v2, pymss_weights, and the AstraF0 0.1.0 checkpoint as assets/astraf0.pt | Downloaded from lj1995/VoiceConversionWebUI on Hugging Face with the hf CLI |
| Port | The WebUI listens on 7865 by default and now picks another free port on its own at startup | 7865 free on localhost, and no system LAN or global proxy |
| Audio path | Special characters such as spaces and parentheses in file paths break FFmpeg calls | Short ASCII folders, for example C:\RVC\dataset |
| Audio devices (real-time) | Input and output must be the same device family, for example MME with MME or WASAPI with WASAPI | An ASIO interface with a decent driver; VoiceMeeter for routing |

## Compatibility

- Windows 10 and 11 x64 for the WebUI, the real-time GUI and the VST plug-in; Ubuntu 24.04 x86_64 is the documented Linux route, macOS is not described in this branch
- Python 3.12 x64 with three requirement sets: requirments_cpu_py312.txt, requirments_cu118_py312.txt, requirments_cu128_py312.txt
- Torch 2.7.1 and torchaudio 2.7.1, either +cu118 for pre-Blackwell NVIDIA cards or +cu128 for the RTX 50 series
- AMD and Intel graphics run through DirectML on Windows or plain CPU; the AstraF0 CPU path uses Numba with up to four compute threads
- Model files: hubert_base, pretrained and pretrained_v2, pymss_weights and the AstraF0 0.1.0 checkpoint, all from lj1995/VoiceConversionWebUI
- Pitch tools visible in the interface: harvest, crepe, rmvpe and fcpe; RMVPE and FCPE weight files were removed from the package in the 27 December 2026 build while the options stay selectable
- Voice packs: .pth models in assets/weights plus .index files in assets/indices; a shareable inference model is around 60 MB, while logs/*.pth checkpoints stay for resuming training
- VST plug-in: 64-bit VST2 DLL or VST3 bundle, Windows 10/11 x64, tested in Studio One; the plug-in and its Python worker should be updated together
- Changelog entries on record: 27 December 2026 (AstraF0 everywhere, CUDA Graph, Windows path and DirectML fixes, dropped RMVPE and FCPE weights), 23 July 2026 (PyMSS separation, GPU resampling), 18 July 2026 (simpler UI, resumable stages, FCPE support, CUDA Graph up to 4.7x faster streaming on an RTX 4090D)

## FAQ

<details>
<summary>Is RVC free and open source?</summary>

Yes. The code is at github.com/RVC-Project/Retrieval-based-Voice-Conversion-WebUI under the MIT license, with a second file listing the licenses of bundled libraries. The pretrained base model was trained on the open VCTK dataset, so the project says there are no licensing concerns there. You pay for your own hardware and electricity.

</details>

<details>
<summary>How much audio do I need for a voice?</summary>

Ten minutes of low-noise speech is the recommended minimum. Quality matters more than length: a clean single-speaker recording with no music or reverb trains better than an hour of noisy material.

</details>

<details>
<summary>Does it sound like the input speaker?</summary>

RVC replaces the source features with top1-retrieved features from the training set, which is designed to avoid the timbre leaking back from the original voice. It is a voice converter, not a text-to-speech engine that reads the original speaker's words.

</details>

<details>
<summary>What is the difference between go-webui.bat and go-realtime_gui.bat?</summary>

go-webui.bat runs webui.py: dataset prep, training, index building and offline conversion on port 7865. go-realtime_gui.bat runs realtime_gui.py, the live window that streams your microphone through a model. Pick the same device family for input and output, for example MME with MME.

</details>

<details>
<summary>FFmpeg fails or the training set throws a UTF-8 error.</summary>

The FAQ says this is usually an audio path problem, not FFmpeg itself. Spaces, parentheses and non-ASCII characters in paths break the calls and break filelist.txt. Move the dataset and the project to short ASCII paths and try again.

</details>

<details>
<summary>Training finished but there is no index file.</summary>

If the console says the training is done and the program closed, the model trained and later errors are cosmetic. A missing index usually means the dataset was large enough that index building stalled on memory; batch processing is the fix. You can also press Train Index again.

</details>

<details>
<summary>The model does not show up under inference timbre.</summary>

Press Refresh timbre list. If it is still missing, check logs for errors, confirm the .pth sits in assets/weights and the .index in assets/indices, and confirm the model was exported as a small inference model from a G checkpoint. A shareable model is around 60 MB; files inside logs/<experiment> are training checkpoints.

</details>

<details>
<summary>The WebUI shows Expecting value: line 1 column 1.</summary>

That is a proxy problem. Turn off the Windows LAN or global proxy, refresh, and restart the app. The same applies to connection errors after the console window was closed: the black window is the server and must stay open.

</details>

<details>
<summary>CUDA runs out of memory.</summary>

For training, lower the batch size; if batch size 1 still fails, the card is too small. For inference, reduce x_pad, x_query, x_center and x_max in config.py. Cards with 4 GB or less are marginal, and 2 GB cards are not usable for training.

</details>

<details>
<summary>Can I run it without the WebUI?</summary>

Yes. python -m infer.cli --model "assets\weights\MODEL.pth" --input "input.wav" --output "output.wav" --pitch 0 --index-rate 0 converts one file. Training stages are separate modules, for example python -m train.preprocess, each with --help. python webui.py --noautoopen starts the UI without a browser for a headless box.

</details>

<details>
<summary>Can I use the voice inside a DAW?</summary>

Yes, through RVCRealtimeVST. The build produces a 64-bit VST2 DLL and a VST3 bundle. The plug-in starts the runtime's python.exe with worker/rvc_worker.py and passes audio through shared memory, and it needs an RVC root with configs/config.py, infer/rtrvc.py and tools/cuda_graph.py.

</details>

<details>
<summary>Which pitch algorithm should I pick?</summary>

rmvpe and fcpe are the common defaults for singing and speech, harvest handles softer material, crepe is a middle ground. Since the 27 December 2026 build all of them run through the AstraF0 checkpoint, and the separate RMVPE and FCPE weight files are no longer shipped.

</details>

<details>
<summary>I replaced an old model and pitch extractor is missing.</summary>

Models without pitch guidance simply skip that step and keep working. If a pitch-guided experiment is resumed, run feature extraction once so the stale pitch caches refresh; older experiments without pitch guidance should be retrained under a new experiment name.

</details>

<details>
<summary>Where can I download RVC 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the RVC 2026 2.3.260718 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: rvc 2026 free download, rvc 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_rvc-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

*Search tags: rvc 2026 · rvc 2026 free download · rvc 2026 full version · rvc 2026 offline installer · rvc 2026 windows 11 · rvc 2026 windows 10 · rvc 2026 setup · rvc 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the MIT License. Copyright (c) 2026 RVC-Project contributors.
