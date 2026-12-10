# .as<T> cast used to work around kaitai's naming lint warning.

meta:
  id: p
  file-extension: .P
  endian: le
  bit-endian: le

seq:
  - id: blocks
    type: block
    repeat: until
    repeat-until: _.size == 0

enums:
  block_type:
    0: end
    1: textures
    2: type2
    3: type3
    4: curves
    5: type5
    8: type8
    9: type9
    10: type10
    11: type11
    12: type12
    13: type13
    14: type14

types:
  block:
    seq:
      - id: size
        type: u2
      - id: type
        type: u2
        enum: block_type
      - id: body
        size: size - 4
        type:
          switch-on: type
          cases:
            'block_type::textures': textures
            'block_type::type2': type2_body
            'block_type::type3': type3_body
            'block_type::curves': curves
            'block_type::type5': type5_body
            'block_type::type8': raw_body
            'block_type::type9': raw_body
            'block_type::type10': raw_body
            'block_type::type11': type11_body
            'block_type::type12': raw_body
            'block_type::type13': raw_body
        if: size != 0

  raw_body:
    seq:
      - id: data
        size-eos: true

  textures:
    seq:
      - id: num_animations
        type: u2
      - id: data_offset
        type: u2
      - id: animation_offsets
        type: u4
        repeat: expr
        repeat-expr: num_animations.as<u2>
    instances:
      animations:
        type: >-
          texture_animation(animation_offsets[_index],
          _index + 1 < num_animations ? animation_offsets[_index + 1] : data_offset)
        repeat: expr
        repeat-expr: num_animations.as<u2>
      rects:
        pos: data_offset
        type: texture_rect
        repeat: eos

  texture_animation:
    params:
      - id: start
        type: u4
      - id: end
        type: u4
    instances:
      frames:
        pos: start
        type: texture_frame
        repeat: expr
        repeat-expr: (end - start) / 4

  texture_frame:
    seq:
      - id: num_rects
        type: u2
      - id: first_rect
        type: u2
        
  texture_rect:
    seq:
      - id: clut_x
        type: b6
      - id: clut_y
        type: b10
      - id: tpage_x
        type: b4
      - id: tpage_y
        type: b1
      - id: tpage_abr
        type: b2
      - id: tpage_tp
        type: b2
      - id: tpage_dtd
        type: b1
      - id: tpage_dfe
        type: b1
      - id: reserved
        type: b5
      - id: u
        type: u1
      - id: v
        type: u1
      - id: w
        type: u1
      - id: h
        type: u1
      - id: x0
        type: s2
      - id: y0
        type: s2
      - id: x1
        type: s2
      - id: y1
        type: s2
      - id: x2
        type: s2
      - id: y2
        type: s2
      - id: x3
        type: s2
      - id: y3
        type: s2
        
  type2_body:
    seq:
      - id: num_offsets
        type: u4
      - id: offsets
        type: u2 
        repeat: expr
        repeat-expr: num_offsets
      - id: data
        size-eos: true
        
  type3_body:
    seq:
      - id: num_offsets
        type: u4
      - id: offsets
        type: u2
        repeat: expr
        repeat-expr: num_offsets.as<u4>
    instances:
      sections:
        type: section_ref(offsets[_index])
        repeat: expr
        repeat-expr: num_offsets.as<u4>

  section_ref:
    params:
      - id: offset
        type: u4
    instances:
      section:
        pos: offset
        type: type3_section
        
  type3_section:
    seq:
      - id: num_meta
        type: u4
      - id: meta
        type: type3_subsection_meta
        repeat: expr
        repeat-expr: num_meta
        
  type3_subsection_meta:
    seq:
      - id: unk0
        type: u1
      - id: unk1
        type: u1
      - id: offset
        type: u2
        
  curves:
    seq:
      - id: num_curves
        type: u2
      - id: data_offset
        type: u2
      - id: sizes
        type: u1
        repeat: expr
        repeat-expr: num_curves.as<u2>
      - id: curves
        type: block_chunk(_index)
        repeat: expr
        repeat-expr: num_curves.as<u2>

  block_chunk:
    params:
      - id: idx
        type: u4
    seq:
      - id: body
        size: _parent.sizes[idx]

  type5_body:
    seq:
      - id: num_data
        type: u4
      - id: data
        type: func_800fa098_arg0
        repeat: expr
        repeat-expr: num_data
        
  func_800fa098_arg0:
    seq:
      - id: unk0
        type: u1
      - id: unk1
        type: u1
      - id: unk2
        type: u1
      - id: unk3
        type: u1
      - id: flags
        type: b26
      - id: transparency_curve
        type: b6
      - id: unk8
        type: u1
      - id: unk9
        type: u1
      - id: unka
        type: u1
      - id: unkb
        type: u1
      - id: unkc
        type: u1
      - id: unkd
        type: u1
      - id: unke
        type: u1
      - id: unkf
        type: u1
      - id: unk10
        type: u1
      - id: unk11
        type: u1
      - id: unk12
        type: u1
      - id: unk13
        type: u1
      - id: unk14
        type: u1
      - id: unk15
        type: u1
      - id: unk16
        type: u1
      - id: unk17
        type: u1
      - id: unk18
        type: array1d(6)
      - id: unk24
        type: array1d(6)
      - id: unk30
        type: array1d(2)
      - id: unk34
        type: array2d(8, 6)
      - id: unk94
        type: array2d(5, 4)
      - id: unkbc
        type: s4
      - id: unkc0
        type: array1d(2)
      - id: r_curve
        type: u1
      - id: g_curve
        type: u1
      - id: b_curve
        type: u1
      - id: unkc7
        type: u1
      - id: unkc8
        type: u1
      - id: unkc9
        type: u1
      - id: unkca
        type: u1
      - id: unkcb
        type: u1
        
  type11_body:
    seq:
      - id: num_offsets
        type: u4
      - id: offsets
        type: u2
        repeat: expr
        repeat-expr: num_offsets
      - id: data
        size-eos: true
        
  array1d:
    params:
      - id: num_value
        type: s4
    seq:
      - id: value
        type: s2
        repeat: expr
        repeat-expr: num_value

  array2d:
    params:
      - id: num_rows
        type: s4
      - id: cols
        type: s4
    seq:
      - id: rows
        type: array1d(cols)
        repeat: expr
        repeat-expr: num_rows
