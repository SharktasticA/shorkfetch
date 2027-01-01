# SHORKFETCH

A cute, shark-themed Linux fetch tool made with speed, consistent output, and both vintage *and* modern hardware support in mind! SHORKFETCH is perhaps not as feature-rich as alternatives like neofetch and fastfetch, but instead focuses on being performant, providing cleaner output, and has text wrapping by default. It is the bundled fetch utility for SHORK Operating Systems like [SHORK 486 and 586](https://github.com/SharktasticA/SHORK-486), but is available for Linux systems in general.

In terms of "cleaner output", SHORKFETCH has a comprehensive focus on providing clean and accurate CPU and GPU name reporting, especially for older hardware, non-x86 architectures, and Intel integrated graphics. It can override a generic, verbose or inaccurate name given by the Linux kernel and the hardware itself, in favour of a name closer to what you expect, even distinguishing generations if no model number that could do so is given. 

<p align="center"><img alt="A screenshot of SHORKFETCH running on Debian 13" src="screenshots/sharktastica-desktop_debian-13.png"></p>



## Help wanted!

SHORKFETCH is young, and I would love to hear from you if you have tried SHORKFETCH and found that (in particular) the **CPU, DE, WM and/or GPU fields** were incorrect or imprecise, or in your opinion, were overly verbose, containing marks like "(R)", "TM", etc. and could likely be shortened without compromising understanding. Feel free to create an issue here or contact me via [email](https://sharktastica.co.uk/contact), Discord (@sharktastica) or Reddit (u/sharktastica), and I will take your feedback on board! Please include a screenshot of your SHORKFETCH's output, some context about your system's real specifications and environment, and especially the following, depending on the issue:

* Host:
    * `cat /sys/class/dmi/id/sys_vendor`
    * `cat /sys/class/dmi/id/board_vendor`
    * `cat /sys/class/dmi/id/product_family`
    * `cat /sys/class/dmi/id/board_name`
    * `cat /sys/class/dmi/id/product_name`
    * `cat /sys/class/dmi/id/product_sku`
* DE/WM: `echo $XDG_CURRENT_DESKTOP`
* CPU: `cat /proc/cpuinfo`
* GPU: `lspci -nn | grep 0300`



## Building & installing

### Arch

SHORKFETCH is available on the [AUR](https://aur.archlinux.org/packages/shorkfetch).

    yay -S shorkfetch

### Nix

#### Run

    nix run github:SharktasticA/shorkfetch

#### Install

    nix profile install github:SharktasticA/shorkfetch

### Everything else

#### Requirements

You will need a C compiler, `make` and libc. SHORKFETCH is most often tested with GCC + glibc or musl.

For Fedora-based systems, it is also advised to have the `sqlite-libs` package installed to ensure RPM packages are counted quickly; otherwise, SHORKFETCH will fall back to a much slower `rpm` command output capture. 

#### Quick/automated install

    curl -fsSL https://raw.githubusercontent.com/SharktasticA/shorkfetch/refs/heads/main/install.sh | bash

#### Manual install

Clone this repository by running `git clone https://github.com/SharktasticA/shorkfetch`, or downloading as a zip file and extracting it. When inside the new directory, run `make install` to install to `/usr/bin` (you may need `sudo` if not installing as root). If you want to install it elsewhere, you can override the install location prefix like `make PREFIX=/usr/local install` to install it to `/usr/local/bin`.

#### Build parameters

Below are some optional parameters you can include when running `make` or `make install`.

* `NO_STR_CLEANING=1`: Configures SHORKFETCH to exclude most code relating to string replacement and cleaning to reduce the binary size by ~1MB and speed up processing time. It is useful for embedded systems and/or systems severely space constrained.

* `X86_ONLY=1`: Configures SHORKFETCH to exclude any code relating to CPU architectures other than x86 to reduce the binary size by ~10KB and speed up processing time. This option is presently used for SHORK 486's, SHORK 586's and SHORK DISC's version of SHORKFETCH.



## Running

    Usage: shorkfetch [OPTIONS]
    Usage: shorkfetch-conf [OPTIONS]

### SHORKFETCH Options

* `--a64-nomen=0|1`: Disable/enable AMD64 nomenclature when displaying 64-bit x86 architecture names; no assignment returns the current setting and exits
    * Only available for x86
* `--abd=0|1`: Disable/enable AMD Bulldozer family-specific core counting; no assignment returns the current setting and exits
    * Only available for x86
    * Enabled: (e.g.) `AMD FX-8350 (4F/8I)`
    * Disabled: (e.g.) `AMD FX-8350 (4C/8T)`
* `--art=0|1`: Disable/enable SHORK ASCII art; no assignment returns the current setting and exits
* `--art-col`: Specifies a custom SHORK ASCII art colour; no assignment returns the current colour and exits
* `--art-space`: Specifies a custom amount of spacing between the SHORK ASCII art and field captions between 0 and 16; no assignment returns the current spacing and exits
* `--bar`: Specifies a custom single-byte character to use for filling in percentage bars with; empty assignment makes blank bars instead; no assignment returns the current character and exits
* `--bar-size`: Specifies a custom percentage bar size between 3 and 18; no assignment returns the current size and exits
* `--bat-nums=0|1`: Disable/enable battery numbers instead of brand and model names; no assignment returns the current setting and exits
* `--bullet`: Specifies a custom single-byte character to use with bulleted list mode and sublists; empty assignment allows lists with no bullets; no assignment returns the current character and exits
* `--bullet-col`: Specifies a custom bullet colour; no assignment returns the current colour and exits
* `--capt-col`: Specifies a custom field caption colour; no assignment returns the current colour and exits
* `--capt-delim`: Specifies a custom single-byte character to use for field caption delimiters; empty assignment turns off delimiters; no assignment returns the current character and exits
* `--capt-space`: Specifies a custom amount of spacing between field captions and their data between 0 and 16; no assignment returns the current spacing and exits
* `--compact=0|1`: Disable/enable compact view; no assignment returns the current setting and exits
* `-c`, `--conf`: Launches SHORKFETCH Configurator and exits
* `--con-names=0|1`: Disable/enable screen connector names; no assignment returns the current setting and exits
* `--cpu-arch=0|1`: Disable/enable CPU architecture name in the CPU field; no assignment returns the current setting and exits
    * Enabled: (e.g.) `Intel Core i5-4200M (x86-64-v3, 2C/4T)`
    * Disabled: (e.g.) `Intel Core i5-4200M (2C/4T)`
    * This extra information is the same as what would be reported in the dedicated CPU architecture field.
* `--data-unit`: Specifies the largest data unit that can be displayed: [b]ytes, [k]ibi, [m]ebi, [g]ibi, [t]ebi, [p]ebi (default); no assignment returns the current unit and exits
* `--dt-capt`: Specifies the current date & time field's caption: "&" ("Datetime", default), "d" ("Date"), "n" ("Now"), "t" ("Time"); no assignment returns the current option and exits
* `--dt-format`: Specifies the strftime-style datetime format the current date & time field should use; no assignment returns the current format and exits
    * [See this reference](https://man7.org/linux/man-pages/man3/strftime.3.html) for a list of specifiers you can use.
* `--esc=0|1`: Disable/enable ANSI escape codes and colour features; no assignment returns the current setting and exits
* `--expr`: Specifies a custom SHORK ASCII art expression; no assignment returns the current expression and exits
* `--fields`: Specifies a custom fields list and order; no assignment returns the list of current fields and exits
* `-h`, `--help`: Shows help information and exits
* `--high-col`: Specifies a custom high data/low charge percentage colour; no assignment returns the current colour and exits
    * For data values, this affects percentages 70 or above.
    * For charge values, this affects percentages 29 or below.
* `--iha=0|1`: Disable/enable Intel Hybrid Architecture-specific core counting; no assignment returns the current setting and exits
    * Only available for x86
    * Enabled: (e.g.) `Intel Core Ultra 7 155H (2L/8E/6P/22T)`
    * Disabled: (e.g.) `Intel Core Ultra 7 155H (16C/22T)`
* `--ip=0|1`: Disable/enable IP address fields; no assignment returns the current setting and exits
* `--low-col`: Specifies a custom low data/high charge percentage colour; no assignment returns the current colour and exits
    * For data values, this affects percentages 29 or below.
    * For charge values, this affects percentages 70 or above.
* `--med-col`: Specifies a custom medium percentage colour; no assignment returns the current colour and exits
    * This affects percentages between 30 and 69.
* `-m`, `--mode`: Selects which view mode to use: [n]ormal (default), [b]ullet list; no assignment returns the current mode and exits
* `--pct`: Selects which percentage type to use: [n]umeric (default), [b]ar, n[o]ne; no assignment returns the current type and exits
* `--plhd`: Specifies a custom single-byte character to use for placeholders; empty assignment makes blank placeholders instead; no assignment returns the current character and exits
* `--plhd-col`: Specifies a placeholder colour; no assignment returns the current colour and exits
* `--os-arch=0|1`: Disable/enable OS compiled architecture in the OS field; no assignment returns the current setting and exits
* `-r`, `--reset`: Resets to default, deletes configuration file and exits
* `--rev=0|1`: Disable/enable showing ARM revision numbers; no assignment returns the current setting and exits
    * Only available for ARM
* `-s`, `--save`: Saves chosen options to a configuration file
* `--sep`: Specifies a custom single-byte character to use for separators; empty assignment makes blank lines instead; no assignment returns the current character and exits
* `--sep-col`: Specifies a custom separator colour; no assignment returns the current colour and exits
* `--time-unit`: Specifies the largest time unit that can be displayed: [y]ears (default), [d]ays, [h]ours, [m]inutes; no assignment returns the current unit and exits
* `--uni-capts=0|1`: Disable/enable uniform field captions; no assignment returns the current setting and exits
* `-v`, `--version`: Displays version number and exits

### SHORKFETCH Configurator Options

* `-h`, `--help`: Shows help information and exits
* `-r`, `--reset`: Resets to default, deletes configuration file and exits
* `-v`, `--version`: Displays version number and exits

### Colours

Below are the available colours for each colour-related option. "off" will use your terminal's foreground colour.

    black           blue            cyan            green  
    magenta         red             white           yellow
    grey            bright_blue     bright_cyan     bright_green
    bright_magenta  bright_red      bright_white    bright_yellow
    off

### Expressions

Below are the available expressions you can use with the `--expr` option.

    normal          alerted         amazed          angry
    crying          drunk           greedy          happy
    pensive         tired           wired

### Fields

Below are possible field names you can use with the `--fields` option. You enter them as a comma-separated list in double quotes. You can use any more than once and in any order, though there is a maximum of 50 fields.

| Field | Description | Lines | Used by default |
| ----- | ----------- | ----- | --------------- |
| (single blank space) | (blank line) | 1 | ✓ |
| `---` | (separator) | 1 | ✓ |
| `log` | Login (user@hostname) | 1 | ✓ |
| `date` | Current date & time | 1 | ✓ |
| `host` | Host computer | 1 | ✓ |
| `os` | Operating system | 1 | ✓ |
| `age` | OS install age | 1 | ✓ |
| `krn` | Kernel | 1 | ✓ |
| `upt` | Uptime | 1 | ✓ |
| `pkgs` | Packages (dpkg, emerge, pacman, pkgtool, rpm, nix, flat & snap) | 1 | ✓ |
| `loc` | Locales | 1 | ✓|
| `scn` | Screens | 1-8 | ✓ |
| `de` | Desktop environment | 1 | ✓ |
| `wm` | Window manager and/or Wayland compositor | 1 | ✓ |
| `trm` | Terminal emulator/console size | 1 | ✓ |
| `sh` | Shell | 1 | ✓ |
| `cpu` | CPU | 1 | ✓ |
| `arch` | CPU architecture | 1 | |
| `gpu` | GPUs | 1-4 | ✓ |
| `ram` | Physical memory | 1 | ✓ |
| `swap` | Swap memory | 1 | ✓ |
| `dsk` | Disk sizes | 1-10 | ✓ |
| `root` | Root partition size | 1 | ✓ |
| `bat` | Batteries | 1-4 | ✓ |
| `lip` | Local IP address | 1 | ✓ |
| `xip` | External IP address | 1 | |
| `clrs` | ANSI escape code base & bright 16-colour palette | 2 | ✓ |
| `clba` | ANSI escape code base 8-colour palette | 1 | |
| `clbr` | ANSI escape code bright 8-colour palette | 1 | |

#### Regarding the login field

When used as the first field, the login field becomes SHORKFETCH's header. It doesn't show a field caption or a bullet point; instead, it uses the field caption colour to distinguish itself. When used elsewhere, the login field becomes a standard field, showing the "Login:" or "Log:" field caption or a bullet point.

#### Regarding the OS install age field

At present, OS install age is estimated from the root directory's creation timestamp. It may be inaccurate on cloned or imaged systems, or if the system clock was wrong at the time.

#### Regarding the cl* fields

The ANSI escape code colour palette fields don't show a field caption or a bullet point by design.

### Configuration

There are two ways you can configure SHORKFETCH to your liking. As listed above, `shorkfetch` has options you can use for customisation. You can use the `--save` option to store your choices in a configuration file. Subsequent saves will append the new options or replace existing ones. The configuration file (it is not recommended to modify this manually):

    ~/.config/shorkutils/shorkfetch.conf

The other way is using the SHORKFETCH Configurator, `shorkfetch-conf`, which is a menu-driven tool that saves as you go. It also provides more context for the available options, previews colour choices, and allows you to build your field list interactively.

To reset SHORKFETCH to its default configuration, simply run `shorkfetch --reset` or `shorkfetch-conf --reset`.

### Notes

#### Using with gay & similar tools

[gay](https://github.com/ms-jpq/gay) can be used to change the colour of stdout piped into it to a random or chosen LGBTQ+ flag. If you use it with SHORKFETCH as-is, you may notice it does not handle the ANSI escape codes SHORKFETCH uses to position its fields and construct colour palettes. You can use the `--no-esc` option to disable all ANSI escape codes to increase compatibility with `gay` and perhaps similar commands with the same issue, though note the aforementioned colour palettes will be disabled.



## Screenshots

### SHORKFETCH on real hardware + Debian 13

<p align="center"><img alt="A screenshot of four different SHORKFETCH configurations running on Debian 13" src="screenshots/sharktastica-desktop_debian-13_tmux.png"></p>

### SHORKFETCH on 86Box + SHORK 486

<p align="center"><img alt="A screenshot of SHORKFETCH running on SHORK 486" src="screenshots/86box_shork-486.png"></p>

<p align="center"><img alt="A screenshot of four different SHORKFETCH configurations running on SHORK 486 running inside 86Box" src="screenshots/86box_shork-486_tmux.png"></p>

### SHORKFETCH on VMware Workstation + SHORK 486

<p align="center"><img alt="A screenshot of four different SHORKFETCH configurations running on SHORK 486 running inside VMware Workstation" src="screenshots/vmware_shork-486_tmux.png"></p>



## Generative AI policy

SHORKFETCH is developed under a policy of **no LLM-generated code or documentation, and no AI-generated images**. PR requests that contain contributions from an LLM bot or are obviously LLM-generated will be denied. I cannot vouch this for third-party libraries, or that the tutorials and sources I may be reading weren't influenced by generative AI content unbeknownst to me, but I will do my best to recognise such and ensure this doesn't affect the things I control. Whatever your views on this subject, I ask that you respect my wish for the SHORK family (SHORK itself, SHORK Utilities and SHORK Entertainment) to be free of such influence as far as is humanly possible.
