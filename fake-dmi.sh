#!/bin/bash

######################################################
## Creates a fakesys directory containing DMI/      ##
## SMBIOS data SHORKFETCH can test with.            ##
######################################################
## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
######################################################
## Kali (links.sharktastica.co.uk)                  ##
######################################################



#SYS_VENDOR="Apple Inc."
#BOARD_VENDOR="Apple Inc."
#PRODUCT_FAMILY="MacBook Pro"
#BOARD_NAME="Mac-6F01561E16C75D06"

#SYS_VENDOR="ASUSTeK COMPUTER INC."
#BOARD_VENDOR="ASUSTeK COMPUTER INC."
#PRODUCT_FAMILY="ROG Strix G16"
#BOARD_NAME="G614PR"

#SYS_VENDOR="ASUS"
#BOARD_VENDOR="ASUSTeK COMPUTER INC."
#PRODUCT_FAMILY="To be filled by O.E.M."
#BOARD_NAME="ROG STRIX X870E-H GAMING WIFI7 HATSUNE MIKU EDITION"

#SYS_VENDOR="Gigabyte Technology Co., Ltd."
#BOARD_VENDOR="Gigabyte Technology Co., Ltd."
#PRODUCT_FAMILY="B550 MB"
#BOARD_NAME="B550I AORUS PRO AX"

#SYS_VENDOR="Gigabyte Technology Co., Ltd."
#BOARD_VENDOR="Gigabyte Technology Co., Ltd."
#PRODUCT_FAMILY="B650 MB"
#BOARD_NAME="B650 GAMING X AX V2"

SYS_VENDOR="IBM"
BOARD_VENDOR="IBM"
PRODUCT_FAMILY="265365U"
BOARD_NAME="265365U"

#SYS_VENDOR="MEDIONPC"
#BOARD_VENDOR="MICRO-STAR INTERNATIONAL CO., LTD"
#PRODUCT_FAMILY=""
#BOARD_NAME="MS-7012"

#SYS_VENDOR="Microsoft Corporation"
#BOARD_VENDOR="Microsoft Corporation"
#PRODUCT_FAMILY="Surface"
#BOARD_NAME="Surface Pro 9"



FAKESYS="$(pwd)/fakesys"
rm -rf "$FAKESYS"
mkdir -p "$FAKESYS/class/dmi/id"
cd "$FAKESYS/class/dmi/id"

if [[ -n "$SYS_VENDOR" ]]; then
    echo "$SYS_VENDOR" > "sys_vendor"
fi

if [[ -n "$BOARD_VENDOR" ]]; then
    echo "$BOARD_VENDOR" > "board_vendor"
fi

if [[ -n "$PRODUCT_FAMILY" ]]; then
    echo "$PRODUCT_FAMILY" > "product_family"
fi

if [[ -n "$BOARD_NAME" ]]; then
    echo "$BOARD_NAME" > "board_name"
fi
