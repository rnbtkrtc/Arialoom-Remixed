# Arialoom Remixed

A lightweight desktop music player and library manager built with C++17 and Qt (Widgets & Multimedia) for Windows and Linux. Tested on **Windows 10** and **Fedora Linux 44**.

## What is Arialoom Remixed?

This is a simple music app I made back in late 2023 while learning OOP with C++. I cleaned it up a bit before uploading it to GitHub, though about 95% of the code is still from 2023.

The reason it's called *Remixed* is because I made an earlier version in Python called **Arialoom** in late 2022 / early 2023.

## Visual
<img width="1106" height="645" alt="output-onlinepngtools(7)" src="https://github.com/user-attachments/assets/5f2db4d8-ab4d-4949-b1fe-0903268fd678" />


## Features

- **Music Library & Playlists:** Import local audio files (`.mp3`, `.wav`, `.flac`, etc.), organize tracks into custom playlists with cover images, and search or sort by name (`A–Z`, `Z–A`) or date (`Newest`, `Oldest`).
- **Playback Controls:** Shuffle, loop (off, playlist, single track), volume control, mute, and seek slider with time preview tooltips.
- **Built-in Downloader:** Download audio tracks or playlists via `yt-dlp` in `m4a`, `opus`, `mp3`, `flac`, or `wav`, with optional metadata and thumbnail embedding.
- **Customizable UI:** Frameless window with Dark, Light, and System Auto themes, plus selectable corner styles (`Square`, `Soft-Rounded`, `Rounded`, `Circular`).
- **Session Persistence:** Optionally restores your last played track, player state, and sorting preference on startup.

## Storage & Directories

> **Info:** Arialoom Remixed splits its user library and internal app data across two main locations:
> - **User Library (`~/ArialoomRemixed/`):** (Home folder)
>   - `Songs/` — Stores all imported and downloaded audio tracks.
>   - `Images/` — Stores custom playlist cover images.
>   - `playlists.json` — Stores your music library index and custom playlists.
> - **Application Data Directory (`%LOCALAPPDATA%/ArialoomRemixed/` on Windows, `~/.local/share/ArialoomRemixed/` on Linux):**
>   - `bin/` — Stores the managed `yt-dlp` and `deno` executables along with their `.version` tracking files.
>   - `appContext.json` — Stores your app settings, theme/corner preferences, volume, and last played session state.

## Prerequisites

### Runtime Dependencies (for YouTube Downloading)
- **`ffmpeg`** (must be installed and available in your system `PATH` with `libmp3lame` support)
- **`yt-dlp`** (automatically downloaded and updated by the app into its application data directory)
- **`deno`** (automatically downloaded if not found in your system `PATH`)

> **Warning — Downloader Errors & YouTube Updates:**
> YouTube updates will occasionally break `yt-dlp` and, as a result, the built-in downloader in this app. When that happens, you can either:
> 1. **Switch `yt-dlp` to the nightly build:** Open a terminal in the `bin/` folder inside the Application Data Directory above and run:
>    ```bash
>    ./yt-dlp --update-to nightly
>    ```
>    *(On Windows: `yt-dlp.exe --update-to nightly`)*
> 2. **Wait for an automatic update:** Wait for the `yt-dlp` team to push a stable fix, the app will automatically update `yt-dlp` based on your configured update interval.

## Built With

- C++17 with Qt Widgets and Qt Multimedia for the desktop application
- `yt-dlp` for media downloading
- `ffmpeg` for audio conversion
- `deno` as the JavaScript runtime for `yt-dlp`

<p align="center">
  <img src="https://cdn.simpleicons.org/cplusplus/00599C" alt="C++" height="48" />&nbsp;&nbsp;
  <img src="https://cdn.simpleicons.org/qt/41CD52" alt="Qt" height="48" />&nbsp;&nbsp;
  <img src="https://cdn.jsdelivr.net/gh/homarr-labs/dashboard-icons/svg/yt-dlp.svg" alt="yt-dlp" height="48" />&nbsp;&nbsp;
  <img src="https://cdn.simpleicons.org/ffmpeg/007808" alt="FFmpeg" height="48" />&nbsp;&nbsp;
  <img src="https://cdn.simpleicons.org/deno/000000" alt="Deno" height="48" />
</p>