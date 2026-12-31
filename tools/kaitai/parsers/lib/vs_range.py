# This is a generated file! Please edit source .ksy file and use kaitai-struct-compiler to rebuild
# type: ignore

import kaitaistruct
from kaitaistruct import KaitaiStruct, KaitaiStream, BytesIO


if getattr(kaitaistruct, 'API_VERSION', (0, 9)) < (0, 11):
    raise Exception("Incompatible Kaitai Struct Python API: 0.11 or later is required, but you have %s" % (kaitaistruct.__version__))

class VsRange(KaitaiStruct):
    def __init__(self, _io, _parent=None, _root=None):
        super(VsRange, self).__init__(_io)
        self._parent = _parent
        self._root = _root or self
        self._read()

    def _read(self):
        self.x = self._io.read_u1()
        self.y = self._io.read_u1()
        self.z = self._io.read_u1()
        self.shape = self._io.read_bits_int_le(3)
        self.angle = self._io.read_bits_int_le(5)


    def _fetch_instances(self):
        pass


