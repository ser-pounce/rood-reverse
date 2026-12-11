# This is a generated file! Please edit source .ksy file and use kaitai-struct-compiler to rebuild
# type: ignore

import kaitaistruct
from kaitaistruct import KaitaiStruct, KaitaiStream, BytesIO
from enum import IntEnum


if getattr(kaitaistruct, 'API_VERSION', (0, 9)) < (0, 11):
    raise Exception("Incompatible Kaitai Struct Python API: 0.11 or later is required, but you have %s" % (kaitaistruct.__version__))

class P(KaitaiStruct):

    class BlockType(IntEnum):
        end = 0
        textures = 1
        texture_scripts = 2
        effect_scripts = 3
        curves = 4
        type5 = 5
        type8 = 8
        type9 = 9
        type10 = 10
        type11 = 11
        type12 = 12
        type13 = 13
        type14 = 14
    def __init__(self, _io, _parent=None, _root=None):
        super(P, self).__init__(_io)
        self._parent = _parent
        self._root = _root or self
        self._read()

    def _read(self):
        self.blocks = []
        i = 0
        while True:
            _ = P.Block(self._io, self, self._root)
            self.blocks.append(_)
            if _.size == 0:
                break
            i += 1


    def _fetch_instances(self):
        pass
        for i in range(len(self.blocks)):
            pass
            self.blocks[i]._fetch_instances()


    class ActorCommandEvent(KaitaiStruct):

        class Command(IntEnum):
            apply_target_effect = 0
            apply_source_effect = 1
            activate_map_tile = 2
            start_trail = 3
            stop_trails = 4
            set_slot_flag = 5
            pause_script = 6
            freeze_cloudstone = 7
            end_source_actor_loop = 8
            reattach_slot = 9
            set_weapon_glow = 10
            play_actor_animation = 11
            unlock_map_lock = 12
            camera_look_at_slot = 13
            camera_reset = 14
            open_battle_ability_window = 15
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ActorCommandEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.command = KaitaiStream.resolve_enum(P.ActorCommandEvent.Command, self._io.read_bits_int_le(7))
            self.arg0 = self._io.read_u1()
            self.arg1 = self._io.read_u1()


        def _fetch_instances(self):
            pass


    class Array1d(KaitaiStruct):
        def __init__(self, num_value, _io, _parent=None, _root=None):
            super(P.Array1d, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.num_value = num_value
            self._read()

        def _read(self):
            self.value = []
            for i in range(self.num_value):
                self.value.append(self._io.read_s2le())



        def _fetch_instances(self):
            pass
            for i in range(len(self.value)):
                pass



    class Array2d(KaitaiStruct):
        def __init__(self, num_rows, cols, _io, _parent=None, _root=None):
            super(P.Array2d, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.num_rows = num_rows
            self.cols = cols
            self._read()

        def _read(self):
            self.rows = []
            for i in range(self.num_rows):
                self.rows.append(P.Array1d(self.cols, self._io, self, self._root))



        def _fetch_instances(self):
            pass
            for i in range(len(self.rows)):
                pass
                self.rows[i]._fetch_instances()



    class Block(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Block, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.size = self._io.read_u2le()
            self.type = KaitaiStream.resolve_enum(P.BlockType, self._io.read_u2le())
            if self.size != 0:
                pass
                _on = self.type
                if _on == P.BlockType.curves:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.Curves(_io__raw_body, self, self._root)
                elif _on == P.BlockType.effect_scripts:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.EffectScripts(_io__raw_body, self, self._root)
                elif _on == P.BlockType.texture_scripts:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.TextureScripts(_io__raw_body, self, self._root)
                elif _on == P.BlockType.textures:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.Textures(_io__raw_body, self, self._root)
                elif _on == P.BlockType.type10:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.RawBody(_io__raw_body, self, self._root)
                elif _on == P.BlockType.type11:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.Type11Body(_io__raw_body, self, self._root)
                elif _on == P.BlockType.type12:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.RawBody(_io__raw_body, self, self._root)
                elif _on == P.BlockType.type13:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.RawBody(_io__raw_body, self, self._root)
                elif _on == P.BlockType.type5:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.Type5Body(_io__raw_body, self, self._root)
                elif _on == P.BlockType.type8:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.RawBody(_io__raw_body, self, self._root)
                elif _on == P.BlockType.type9:
                    pass
                    self._raw_body = self._io.read_bytes(self.size - 4)
                    _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                    self.body = P.RawBody(_io__raw_body, self, self._root)
                else:
                    pass
                    self.body = self._io.read_bytes(self.size - 4)



        def _fetch_instances(self):
            pass
            if self.size != 0:
                pass
                _on = self.type
                if _on == P.BlockType.curves:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.effect_scripts:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.texture_scripts:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.textures:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.type10:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.type11:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.type12:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.type13:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.type5:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.type8:
                    pass
                    self.body._fetch_instances()
                elif _on == P.BlockType.type9:
                    pass
                    self.body._fetch_instances()
                else:
                    pass



    class CameraShakeEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.CameraShakeEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.reserved0 = self._io.read_bits_int_le(7)
            if not self.reserved0 == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved0, self._io, u"/types/camera_shake_event/seq/1")
            self.reserved1 = self._io.read_u2le()
            if not self.reserved1 == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved1, self._io, u"/types/camera_shake_event/seq/2")
            self.lateral = self._io.read_bits_int_le(1) != 0
            self.vertical = self._io.read_bits_int_le(1) != 0
            self.forward = self._io.read_bits_int_le(1) != 0
            self.roll = self._io.read_bits_int_le(1) != 0
            self.pattern = self._io.read_bits_int_le(5)
            self.amplitude = self._io.read_bits_int_le(7)
            self.frequency_is_curve = self._io.read_bits_int_le(1) != 0
            self.frequency = self._io.read_bits_int_le(7)
            self.jitter_is_curve = self._io.read_bits_int_le(1) != 0
            self.jitter = self._io.read_bits_int_le(7)


        def _fetch_instances(self):
            pass


    class ColorEvent(KaitaiStruct):

        class ColorMode(IntEnum):
            add = 0
            half_add = 1
            grayscale_tint = 2
            dim_grayscale_tint = 3
            add_from_base = 4
            half_add_from_base = 5
            grayscale_tint_from_base = 6
            dim_grayscale_tint_from_base = 7
            reset = 8
            pulse_add_from_base = 9
            cancel = 11
            invert_add = 12
            three_quarters_add_from_base = 13
            reset_final = 15
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ColorEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_u2le()
            self.duration = self._io.read_u2le()
            self.r_offset = self._io.read_u1()
            self.g_offset = self._io.read_u1()
            self.b_offset = self._io.read_u1()
            self.mode = KaitaiStream.resolve_enum(P.ColorEvent.ColorMode, self._io.read_u1())


        def _fetch_instances(self):
            pass


    class Curve(KaitaiStruct):
        def __init__(self, num_samples, _io, _parent=None, _root=None):
            super(P.Curve, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.num_samples = num_samples
            self._read()

        def _read(self):
            self.samples = []
            for i in range(self.num_samples):
                self.samples.append(self._io.read_u1())



        def _fetch_instances(self):
            pass
            for i in range(len(self.samples)):
                pass



    class Curves(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Curves, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_curves = self._io.read_u2le()
            if not self.num_curves <= 32:
                raise kaitaistruct.ValidationGreaterThanError(32, self.num_curves, self._io, u"/types/curves/seq/0")
            self.data_offset = self._io.read_u2le()
            _ = self.data_offset
            if not _ == 4 + self.num_curves:
                raise kaitaistruct.ValidationExprError(self.data_offset, self._io, u"/types/curves/seq/1")
            self.sample_counts = []
            for i in range(self.num_curves):
                self.sample_counts.append(self._io.read_u1())

            self.curves = []
            for i in range(self.num_curves):
                self.curves.append(P.Curve(self.sample_counts[i], self._io, self, self._root))

            self.reserved = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass
            for i in range(len(self.sample_counts)):
                pass

            for i in range(len(self.curves)):
                pass
                self.curves[i]._fetch_instances()



    class EffectScript(KaitaiStruct):
        def __init__(self, start, _io, _parent=None, _root=None):
            super(P.EffectScript, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.start = start
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass
            _ = self.num_tracks
            if hasattr(self, '_m_num_tracks'):
                pass

            _ = self.tracks
            if hasattr(self, '_m_tracks'):
                pass
                for i in range(len(self._m_tracks)):
                    pass
                    self._m_tracks[i]._fetch_instances()



        @property
        def num_tracks(self):
            if hasattr(self, '_m_num_tracks'):
                return self._m_num_tracks

            _pos = self._io.pos()
            self._io.seek(self.start)
            self._m_num_tracks = self._io.read_u4le()
            self._io.seek(_pos)
            return getattr(self, '_m_num_tracks', None)

        @property
        def tracks(self):
            if hasattr(self, '_m_tracks'):
                return self._m_tracks

            _pos = self._io.pos()
            self._io.seek(self.start + 4)
            self._m_tracks = []
            for i in range(self.num_tracks):
                self._m_tracks.append(P.Track(self._io, self, self._root))

            self._io.seek(_pos)
            return getattr(self, '_m_tracks', None)


    class EffectScripts(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.EffectScripts, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_scripts = self._io.read_u4le()
            self.script_offsets = []
            for i in range(self.num_scripts):
                self.script_offsets.append(self._io.read_u2le())



        def _fetch_instances(self):
            pass
            for i in range(len(self.script_offsets)):
                pass

            _ = self.scripts
            if hasattr(self, '_m_scripts'):
                pass
                for i in range(len(self._m_scripts)):
                    pass
                    self._m_scripts[i]._fetch_instances()



        @property
        def scripts(self):
            if hasattr(self, '_m_scripts'):
                return self._m_scripts

            self._m_scripts = []
            for i in range(self.num_scripts):
                self._m_scripts.append(P.EffectScript(self.script_offsets[i], self._io, self, self._root))

            return getattr(self, '_m_scripts', None)


    class Func800fa098Arg0(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Func800fa098Arg0, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.unk0 = self._io.read_u1()
            self.unk1 = self._io.read_u1()
            self.unk2 = self._io.read_u1()
            self.unk3 = self._io.read_u1()
            self.flags = self._io.read_bits_int_le(26)
            self.transparency_curve = self._io.read_bits_int_le(6)
            self.unk8 = self._io.read_u1()
            self.unk9 = self._io.read_u1()
            self.unka = self._io.read_u1()
            self.unkb = self._io.read_u1()
            self.unkc = self._io.read_u1()
            self.unkd = self._io.read_u1()
            self.unke = self._io.read_u1()
            self.unkf = self._io.read_u1()
            self.unk10 = self._io.read_u1()
            self.unk11 = self._io.read_u1()
            self.unk12 = self._io.read_u1()
            self.unk13 = self._io.read_u1()
            self.unk14 = self._io.read_u1()
            self.unk15 = self._io.read_u1()
            self.unk16 = self._io.read_u1()
            self.unk17 = self._io.read_u1()
            self.unk18 = P.Array1d(6, self._io, self, self._root)
            self.unk24 = P.Array1d(6, self._io, self, self._root)
            self.unk30 = P.Array1d(2, self._io, self, self._root)
            self.unk34 = P.Array2d(8, 6, self._io, self, self._root)
            self.unk94 = P.Array2d(5, 4, self._io, self, self._root)
            self.unkbc = self._io.read_s4le()
            self.unkc0 = P.Array1d(2, self._io, self, self._root)
            self.r_curve = self._io.read_u1()
            self.g_curve = self._io.read_u1()
            self.b_curve = self._io.read_u1()
            self.reserved = self._io.read_u1()
            if not self.reserved == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved, self._io, u"/types/func_800fa098_arg0/seq/32")
            self.unkc8 = self._io.read_u1()
            self.unkc9 = self._io.read_u1()
            self.unkca = self._io.read_u1()
            self.unkcb = self._io.read_u1()


        def _fetch_instances(self):
            pass
            self.unk18._fetch_instances()
            self.unk24._fetch_instances()
            self.unk30._fetch_instances()
            self.unk34._fetch_instances()
            self.unk94._fetch_instances()
            self.unkc0._fetch_instances()


    class ImpactEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ImpactEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.scripts = []
            for i in range(7):
                self.scripts.append(self._io.read_u1())

            self.frame = self._io.read_u1()
            self.delay = self._io.read_u1()
            self.reserved = self._io.read_bytes(3)


        def _fetch_instances(self):
            pass
            for i in range(len(self.scripts)):
                pass



    class NoOperand(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.NoOperand, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass


    class ParticleEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.ParticleEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(8)
            self.duration = self._io.read_bits_int_le(8)
            self.depth_mode = self._io.read_bits_int_le(4)
            self.particle_index = self._io.read_bits_int_le(6)
            self.scale = self._io.read_bits_int_le(6)


        def _fetch_instances(self):
            pass


    class RawBody(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.RawBody, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.data = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass


    class RawEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.RawEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.data = self._io.read_u4le()


        def _fetch_instances(self):
            pass


    class RenderEvent(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.RenderEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.lifetime = self._io.read_bits_int_le(9)
            self.renderer = self._io.read_bits_int_le(3)
            self.definition = self._io.read_bits_int_le(6)
            self.unk27 = self._io.read_bits_int_le(5)
            self.param = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class SetFrame(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SetFrame, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame_index = self._io.read_bits_int_le(16)
            self.duration = self._io.read_bits_int_le(8)
            self.draw_mode = self._io.read_bits_int_le(4)


        def _fetch_instances(self):
            pass


    class SetOffset(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SetOffset, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.x = self._io.read_bits_int_le(14)
            self.y = self._io.read_bits_int_le(14)


        def _fetch_instances(self):
            pass


    class SoundEvent(KaitaiStruct):

        class Source(IntEnum):
            global_sfx = 0
            effect_sfx = 1
            cutscene = 2
            effect_sfx_alias = 3
        def __init__(self, _io, _parent=None, _root=None):
            super(P.SoundEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.sound_id = self._io.read_bits_int_le(9)
            self.source = KaitaiStream.resolve_enum(P.SoundEvent.Source, self._io.read_bits_int_le(2))
            self.positional = self._io.read_bits_int_le(2)
            self.anchor = self._io.read_bits_int_le(6)
            self.unk28 = self._io.read_bits_int_le(4)


        def _fetch_instances(self):
            pass


    class TextureAnimation(KaitaiStruct):
        def __init__(self, start, end, _io, _parent=None, _root=None):
            super(P.TextureAnimation, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.start = start
            self.end = end
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass
            _ = self.frames
            if hasattr(self, '_m_frames'):
                pass
                for i in range(len(self._m_frames)):
                    pass
                    self._m_frames[i]._fetch_instances()



        @property
        def frames(self):
            if hasattr(self, '_m_frames'):
                return self._m_frames

            _pos = self._io.pos()
            self._io.seek(self.start)
            self._m_frames = []
            for i in range((self.end - self.start) // 4):
                self._m_frames.append(P.TextureFrame(self._io, self, self._root))

            self._io.seek(_pos)
            return getattr(self, '_m_frames', None)


    class TextureFrame(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureFrame, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_rects = self._io.read_u2le()
            self.first_rect = self._io.read_u2le()


        def _fetch_instances(self):
            pass


    class TextureRect(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureRect, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.clut_x = self._io.read_bits_int_le(6)
            self.clut_y = self._io.read_bits_int_le(10)
            self.tpage_x = self._io.read_bits_int_le(4)
            self.tpage_y = self._io.read_bits_int_le(1) != 0
            self.tpage_abr = self._io.read_bits_int_le(2)
            self.tpage_tp = self._io.read_bits_int_le(2)
            self.tpage_dtd = self._io.read_bits_int_le(1) != 0
            self.tpage_dfe = self._io.read_bits_int_le(1) != 0
            self.reserved = self._io.read_bits_int_le(5)
            if not self.reserved == 0:
                raise kaitaistruct.ValidationNotEqualError(0, self.reserved, self._io, u"/types/texture_rect/seq/8")
            self.u = self._io.read_u1()
            self.v = self._io.read_u1()
            self.w = self._io.read_u1()
            self.h = self._io.read_u1()
            self.x0 = self._io.read_s2le()
            self.y0 = self._io.read_s2le()
            self.x1 = self._io.read_s2le()
            self.y1 = self._io.read_s2le()
            self.x2 = self._io.read_s2le()
            self.y2 = self._io.read_s2le()
            self.x3 = self._io.read_s2le()
            self.y3 = self._io.read_s2le()


        def _fetch_instances(self):
            pass


    class TextureScript(KaitaiStruct):
        def __init__(self, start, _io, _parent=None, _root=None):
            super(P.TextureScript, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self.start = start
            self._read()

        def _read(self):
            pass


        def _fetch_instances(self):
            pass
            _ = self.commands
            if hasattr(self, '_m_commands'):
                pass
                for i in range(len(self._m_commands)):
                    pass
                    self._m_commands[i]._fetch_instances()



        @property
        def commands(self):
            if hasattr(self, '_m_commands'):
                return self._m_commands

            _pos = self._io.pos()
            self._io.seek(self.start)
            self._m_commands = []
            i = 0
            while True:
                _ = P.TextureScriptCommand(self._io, self, self._root)
                self._m_commands.append(_)
                if  ((_.op == P.TextureScriptCommand.ScriptOp.loop) or (_.op == P.TextureScriptCommand.ScriptOp.stop)) :
                    break
                i += 1
            self._io.seek(_pos)
            return getattr(self, '_m_commands', None)


    class TextureScriptCommand(KaitaiStruct):

        class ScriptOp(IntEnum):
            set_frame = 0
            set_offset = 1
            loop = 2
            stop = 3
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureScriptCommand, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            _on = self.op
            if _on == P.TextureScriptCommand.ScriptOp.set_frame:
                pass
                self._raw_body = self._io.read_bytes(4)
                _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                self.body = P.SetFrame(_io__raw_body, self, self._root)
            elif _on == P.TextureScriptCommand.ScriptOp.set_offset:
                pass
                self._raw_body = self._io.read_bytes(4)
                _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                self.body = P.SetOffset(_io__raw_body, self, self._root)
            else:
                pass
                self._raw_body = self._io.read_bytes(4)
                _io__raw_body = KaitaiStream(BytesIO(self._raw_body))
                self.body = P.NoOperand(_io__raw_body, self, self._root)


        def _fetch_instances(self):
            pass
            _on = self.op
            if _on == P.TextureScriptCommand.ScriptOp.set_frame:
                pass
                self.body._fetch_instances()
            elif _on == P.TextureScriptCommand.ScriptOp.set_offset:
                pass
                self.body._fetch_instances()
            else:
                pass
                self.body._fetch_instances()
            _ = self.op_byte
            if hasattr(self, '_m_op_byte'):
                pass


        @property
        def op(self):
            if hasattr(self, '_m_op'):
                return self._m_op

            self._m_op = KaitaiStream.resolve_enum(P.TextureScriptCommand.ScriptOp, self.op_byte >> 4)
            return getattr(self, '_m_op', None)

        @property
        def op_byte(self):
            if hasattr(self, '_m_op_byte'):
                return self._m_op_byte

            _pos = self._io.pos()
            self._io.seek(self._io.pos() + 3)
            self._m_op_byte = self._io.read_u1()
            self._io.seek(_pos)
            return getattr(self, '_m_op_byte', None)


    class TextureScripts(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.TextureScripts, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_scripts = self._io.read_u4le()
            self.script_offsets = []
            for i in range(self.num_scripts):
                self.script_offsets.append(self._io.read_u2le())



        def _fetch_instances(self):
            pass
            for i in range(len(self.script_offsets)):
                pass

            _ = self.scripts
            if hasattr(self, '_m_scripts'):
                pass
                for i in range(len(self._m_scripts)):
                    pass
                    self._m_scripts[i]._fetch_instances()



        @property
        def scripts(self):
            if hasattr(self, '_m_scripts'):
                return self._m_scripts

            self._m_scripts = []
            for i in range(self.num_scripts):
                self._m_scripts.append(P.TextureScript(self.script_offsets[i], self._io, self, self._root))

            return getattr(self, '_m_scripts', None)


    class Textures(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Textures, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_animations = self._io.read_u2le()
            self.data_offset = self._io.read_u2le()
            self.animation_offsets = []
            for i in range(self.num_animations):
                self.animation_offsets.append(self._io.read_u4le())



        def _fetch_instances(self):
            pass
            for i in range(len(self.animation_offsets)):
                pass

            _ = self.animations
            if hasattr(self, '_m_animations'):
                pass
                for i in range(len(self._m_animations)):
                    pass
                    self._m_animations[i]._fetch_instances()


            _ = self.rects
            if hasattr(self, '_m_rects'):
                pass
                for i in range(len(self._m_rects)):
                    pass
                    self._m_rects[i]._fetch_instances()



        @property
        def animations(self):
            if hasattr(self, '_m_animations'):
                return self._m_animations

            self._m_animations = []
            for i in range(self.num_animations):
                self._m_animations.append(P.TextureAnimation(self.animation_offsets[i], (self.animation_offsets[i + 1] if i + 1 < self.num_animations else self.data_offset), self._io, self, self._root))

            return getattr(self, '_m_animations', None)

        @property
        def rects(self):
            if hasattr(self, '_m_rects'):
                return self._m_rects

            _pos = self._io.pos()
            self._io.seek(self.data_offset)
            self._m_rects = []
            i = 0
            while not self._io.is_eof():
                self._m_rects.append(P.TextureRect(self._io, self, self._root))
                i += 1

            self._io.seek(_pos)
            return getattr(self, '_m_rects', None)


    class Track(KaitaiStruct):

        class TrackType(IntEnum):
            particle = 1
            sound = 2
            impact = 3
            render = 4
            vibration = 5
            source_actor_color = 6
            target_actor_color = 7
            other_actor_color = 8
            scene_color = 9
            background_color = 10
            type11 = 11
            actor_command = 12
            camera_shake = 13
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Track, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.type = KaitaiStream.resolve_enum(P.Track.TrackType, self._io.read_u1())
            self.num_events = self._io.read_u1()
            self.events_offset = self._io.read_u2le()


        def _fetch_instances(self):
            pass
            _ = self.events
            if hasattr(self, '_m_events'):
                pass
                for i in range(len(self._m_events)):
                    pass
                    _on = self.type
                    if _on == P.Track.TrackType.actor_command:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.background_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.camera_shake:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.impact:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.other_actor_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.particle:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.render:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.scene_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.sound:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.source_actor_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.target_actor_color:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.type11:
                        pass
                        self._m_events[i]._fetch_instances()
                    elif _on == P.Track.TrackType.vibration:
                        pass
                        self._m_events[i]._fetch_instances()



        @property
        def events(self):
            if hasattr(self, '_m_events'):
                return self._m_events

            _pos = self._io.pos()
            self._io.seek(self.events_offset)
            self._m_events = []
            for i in range(self.num_events):
                _on = self.type
                if _on == P.Track.TrackType.actor_command:
                    pass
                    self._m_events.append(P.ActorCommandEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.background_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.camera_shake:
                    pass
                    self._m_events.append(P.CameraShakeEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.impact:
                    pass
                    self._m_events.append(P.ImpactEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.other_actor_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.particle:
                    pass
                    self._m_events.append(P.ParticleEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.render:
                    pass
                    self._m_events.append(P.RenderEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.scene_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.sound:
                    pass
                    self._m_events.append(P.SoundEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.source_actor_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.target_actor_color:
                    pass
                    self._m_events.append(P.ColorEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.type11:
                    pass
                    self._m_events.append(P.RawEvent(self._io, self, self._root))
                elif _on == P.Track.TrackType.vibration:
                    pass
                    self._m_events.append(P.VibrationEvent(self._io, self, self._root))

            self._io.seek(_pos)
            return getattr(self, '_m_events', None)


    class Type11Body(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Type11Body, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_offsets = self._io.read_u4le()
            self.offsets = []
            for i in range(self.num_offsets):
                self.offsets.append(self._io.read_u2le())

            self.data = self._io.read_bytes_full()


        def _fetch_instances(self):
            pass
            for i in range(len(self.offsets)):
                pass



    class Type5Body(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(P.Type5Body, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.num_data = self._io.read_u4le()
            self.data = []
            for i in range(self.num_data):
                self.data.append(P.Func800fa098Arg0(self._io, self, self._root))



        def _fetch_instances(self):
            pass
            for i in range(len(self.data)):
                pass
                self.data[i]._fetch_instances()



    class VibrationEvent(KaitaiStruct):

        class Condition(IntEnum):
            always = 0
            source_is_player = 1
            target_is_player = 2
            any_target_is_player = 3
        def __init__(self, _io, _parent=None, _root=None):
            super(P.VibrationEvent, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.frame = self._io.read_bits_int_le(9)
            self.pattern = self._io.read_bits_int_le(5)
            self.condition = KaitaiStream.resolve_enum(P.VibrationEvent.Condition, self._io.read_bits_int_le(2))
            self.reserved = self._io.read_u2le()


        def _fetch_instances(self):
            pass



