"""Install ZUN's 2001 Shuusou Gyoku MIDIs into a local GIAN07 archive."""
import hashlib
from pathlib import Path
import struct
from urllib.request import urlopen

ROOT = Path(__file__).resolve().parent
CACHE = ROOT / "build" / "zun"
SOURCE = "https://www16.big.or.jp/~zun/data/smf/"
# ssg_01 through ssg_19, in the same order as the music room
HASHES = [
    "81c37bda046b5cac0bec37b59905fab6c80e11888ac3c620c63df6a861065181",
    "601b78d0f02a9ecf1f7969ae1a13d11aab41c6a8929790f8b269498b3dc500ba",
    "82d730cd77aff2688870d726253bc1f07493a28877ba54707d8ad7102cd88cb1",
    "f9c29a6b69c4f2b10d49eb648fd0c7ca04f62cdb6daa22fd7299f5a8726fd746",
    "15e8113a91ab7baace6eedb7d3575088fee01be846c43626a3dfc41443fda266",
    "b6a3fe4ae1ea5a4b6f76369ba9af88e35dd7939917fe75955e083156753b95d6",
    "3703c2771e2e529c88d7aeac16e33c82ce4f3e75e72ece47da0b3fe6d889ddb0",
    "104ff82431bc30f28f00886e5d48dbaaeb87d2b6cb54c08b9d69b60c8e319118",
    "57c77726000286069627022006d70ef5dff992a3e512d8dbd6299e89b4b49d52",
    "7ff1ca5256808974c0529fd4c2bd13f5bc21bcd55c10940193bb180c5252b73f",
    "ac8b6c25f6af9f38131a7bd2289ae309c066721fda1182c56de2887228b915b3",
    "b1f34b348b0df2991ee0a11ca04dcb993171b39dfb7dd80f06930815d971f8f6",
    "3d5c8474bc5c138f6054a9c616db3cae3edd2622673027a1169eec63385c5565",
    "fbc80eba822f89637384a54b10a20069c1e2c68d4d382ee7e01e02cd79d35714",
    "384b80c93bb6c2b61fa526f7efd7be62d37b8491038934a2b03992029ce02764",
    "e02e19e6a1bc092e680163cef73de75bb68a9cccf50abe0f9833353afe6194a4",
    "4b7ba0f8c904ea9a95628b9ed7bc7e26a4bc408083e4617675cfe616a0199976",
    "5ac62b8c261f467ed4479cb061b85065fe54939a8f903c26632ec368b4fb8926",
    "a3c0c65edfda1f7858e9b1dcfedc96aa0ae33031d6aa977bb73a6792740e2065",
]


def fetch(number, expected):
    path = CACHE / f"ssg_{number:02}.mid"
    if path.exists():
        data = path.read_bytes()
    else:
        with urlopen(SOURCE + path.name, timeout=30) as response:
            data = response.read()
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f"Unexpected MIDI file {path.name}")
    if not path.exists():
        path.write_bytes(data)
    return data


def literals(data):
    # Same 9-bit literals and 14-bit terminator as LZ_UTY.cpp Compress.
    encoded = bytearray()
    bits = count = 0
    for byte in data:
        bits = (bits << 9) | 256 | byte
        count += 9
        while count >= 8:
            count -= 8
            encoded.append(bits >> count)
            bits &= (1 << count) - 1
    if count:
        encoded.append(bits << (8 - count))
    return bytes(encoded) + bytes(2)


def repack(original):
    magic, checksum, count = struct.unpack_from("<III", original)
    if magic != 0x1A474250 or count != 20:
        raise ValueError("Expected a 20-track GIAN07 MUSIC.DAT")
    entries = list(struct.iter_unpack("<III", original[12:252]))
    if sum(map(sum, entries)) & 0xffffffff != checksum:
        raise ValueError("Invalid original directory")
    result = bytearray(252)
    total = 0
    for index, (size, offset, check) in enumerate(entries):
        end = entries[index+1][1] if index < 19 else len(original)
        packed = original[offset:end]
        if not packed or sum(packed) != check:
            raise ValueError(f"Invalid original slot {index}")
        if index < 19:
            midi = fetch(index+1, HASHES[index])
            size, packed = len(midi), literals(midi)
        entry = size, len(result), sum(packed)
        struct.pack_into("<III", result, 12+12*index, *entry)
        total += sum(entry)
        result.extend(packed)
    struct.pack_into("<III", result, 0, magic, total & 0xffffffff, count)
    return result


if __name__ == "__main__":
    CACHE.mkdir(parents=True, exist_ok=True)
    target = ROOT / "MUSIC.DAT"
    backup = ROOT / "MUSIC.original.DAT"
    current = target.read_bytes()
    original = backup.read_bytes() if backup.exists() else current
    updated = repack(original)
    if current != updated:
        if current != original:
            raise ValueError("MUSIC.DAT differs from both versions, keeping it intact")
        if not backup.exists():
            with backup.open("xb") as output:
                output.write(original)
        temporary = ROOT / "MUSIC.new.DAT"
        temporary.write_bytes(updated)
        temporary.replace(target)
    print("Installed 19 website tracks and retained Titled Maid")
