#!/usr/bin/env python

# Dumps learnset NARC to JSON

import json
import pathlib
import struct

# Get path to pokeheartgold root
# This file: scripts/dump_wotbl.py
project_root = pathlib.Path(__file__).parent.parent

# Get path to existing wotbl.narc
wotbl_narc = project_root / "files/poketool/personal/wotbl.narc"

# Load move constants
moves_h = project_root / "include/constants/moves.h"
with moves_h.open() as fp:
    moves = [
        line.split()[1]
        for line in fp
        if line.startswith("#define MOVE_")
        and not line.startswith("#define MOVE_ATTRIBUTE_")
    ]

# Load species constants
species_h = project_root / "include/constants/species.h"
with species_h.open() as fp:
    species_list = [
        line.split()[1]
        for line in fp
        if line.startswith("#define SPECIES_") and "MANAPHY_EGG" not in line
    ]

# Parse NARC
with wotbl_narc.open("rb") as narc:
    narc_magic, bom, version, filesize, headersize, sections = struct.unpack(
        b"<4sHHLHH", narc.read(16)
    )
    assert narc_magic == b"NARC"
    assert bom == 0xFFFE
    assert version == 0x0100

    # FATB
    btaf_magic, btaf_size, btaf_count = struct.unpack("<4sLL", narc.read(12))
    assert btaf_magic == b"BTAF"
    assert btaf_count * 8 + 12 == btaf_size
    offsets = list(struct.iter_unpack("<LL", narc.read(btaf_count * 8)))

    # FNTB
    btnf_magic, btnf_size = struct.unpack(b"<4sL", narc.read(8))
    assert btnf_magic == b"BTNF"
    narc.read(btnf_size - 8)

    # FIMG
    gmif_magic, gmif_size = struct.unpack(b"<4sL", narc.read(8))
    assert gmif_magic == b"GMIF"
    narc_data_flat = narc.read(gmif_size - 8)

# Each FATB entry corresponds to one Pokemon, including alternate Formes.
# They represent the start and end offsets within the GMIF data block.
# For each Pokemon, the data structure is as follows:
#   Each entry is a packed u16
#   Lower 9 bits = move ID
#   Upper 7 bits = level
#   End of list marker is 0xFFFF
learnsets = {
    "learnsets": [
        {
            "species": species,
            "moves": [
                {"level": short >> 9, "move": moves[short & 0x1FF]}
                for short, in struct.iter_unpack("<H", narc_data_flat[start:end])
                if short not in (0xFFFF, 0)
            ],
        }
        for species, (start, end) in zip(species_list, offsets)
    ]
}

# Write output
wotbl_json = wotbl_narc.with_suffix(".json")
with wotbl_json.open("w") as ofp:
    json.dump(learnsets, ofp, indent=4)
