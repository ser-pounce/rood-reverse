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
    1: texture_animations
    2: texture_scripts
    3: effect_timelines
    4: curves
    5: effect_definitions
    8: effect_scripts
    9: effect_settings
    10: effect_locators
    11: vibration_patterns
    12: sfx_bank
    13: sample_stream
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
            'block_type::texture_animations': texture_animations
            'block_type::texture_scripts': texture_scripts
            'block_type::effect_timelines': effect_timelines
            'block_type::curves': curves
            'block_type::effect_definitions': effect_definitions
            'block_type::effect_scripts': effect_scripts
            'block_type::effect_settings': effect_settings
            'block_type::effect_locators': effect_locators
            'block_type::vibration_patterns': vibration_patterns
            'block_type::sfx_bank': sfx_bank
            'block_type::sample_stream': sample_stream
        if: size != 0

  raw_body:
    seq:
      - id: data
        size-eos: true

  texture_animations:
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
        type: b9
      - id: semi_transparent
        type: b1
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
        valid: 0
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
        
  texture_scripts:
    seq:
      - id: num_scripts
        type: u4
      - id: script_offsets
        type: u2
        repeat: expr
        repeat-expr: num_scripts.as<u4>
      - id: padding
        size: (4 - _io.pos % 4) % 4
        valid:
          expr: _.length == 0 or (_[0] == 0 and _[1] == 0)
        doc: align4. Zero in all files.
    instances:
      scripts:
        type: texture_script(script_offsets[_index])
        repeat: expr
        repeat-expr: num_scripts.as<u4>

  texture_script:
    params:
      - id: start
        type: u4
    instances:
      commands:
        pos: start
        type: texture_script_command
        repeat: until
        repeat-until: >-
          _.op == texture_script_command::script_op::loop
          or _.op == texture_script_command::script_op::stop

  texture_script_command:
    seq:
      - id: body
        size: 4
        type:
          switch-on: op
          cases:
            'script_op::set_frame': set_frame
            'script_op::set_offset': set_offset
            _: no_operand
    instances:
      op_byte:
        pos: _io.pos + 3
        type: u1
      op:
        value: op_byte >> 4
        enum: script_op
    enums:
      script_op:
        0: set_frame
        1: set_offset
        2: loop # restart the script from its first command
        3: stop # hold the current frame

  set_frame:
    seq:
      - id: frame_index
        type: b16
      - id: duration
        type: b8
      - id: draw_mode
        type: b4

  set_offset:
    seq:
      - id: x
        type: b14
      - id: y
        type: b14

  no_operand:
    seq: []

  effect_timelines:
    seq:
      - id: num_timelines
        type: u4
      - id: timeline_offsets
        type: u2
        repeat: expr
        repeat-expr: num_timelines.as<u4>
      - id: unused
        size: (4 - _io.pos % 4) % 4
        doc: align4. Never read by the game. Nonzero in about a third of the files.
    instances:
      timelines:
        type: effect_timeline(timeline_offsets[_index])
        repeat: expr
        repeat-expr: num_timelines.as<u4>

  effect_timeline:
    params:
      - id: start
        type: u4
    instances:
      num_tracks:
        pos: start
        type: u4
      tracks:
        pos: start + 4
        type: track
        repeat: expr
        repeat-expr: num_tracks

  track:
    seq:
      - id: type
        type: u1
        enum: track_type
      - id: num_events
        type: u1
      - id: events_offset
        type: u2
    instances:
      events:
        pos: events_offset
        repeat: expr
        repeat-expr: num_events
        type:
          switch-on: type
          cases:
            'track_type::particle': particle_event
            'track_type::sound': sound_event
            'track_type::impact': impact_event
            'track_type::render': render_event
            'track_type::vibration': vibration_event
            'track_type::source_actor_color': color_event
            'track_type::target_actor_color': color_event
            'track_type::other_actor_color': color_event
            'track_type::scene_color': color_event
            'track_type::background_color': color_event
            'track_type::type11': raw_event
            'track_type::actor_command': actor_command_event
            'track_type::camera_shake': camera_shake_event
    enums:
      track_type:
        1: particle
        2: sound
        3: impact
        4: render
        5: vibration
        6: source_actor_color
        7: target_actor_color
        8: other_actor_color
        9: scene_color
        10: background_color
        11: type11
        12: actor_command
        13: camera_shake

  particle_event:
    seq:
      - id: frame
        type: b8
      - id: duration
        type: b8
      - id: depth_mode
        type: b4
      - id: particle_index
        type: b6
      - id: scale
        type: b6

  sound_event:
    seq:
      - id: frame
        type: b9
      - id: sound_id
        type: b9
      - id: source
        type: b2
        enum: source
      - id: positional
        type: b2
      - id: anchor
        type: b6
      - id: unk28
        type: b4
    enums:
      source:
        0: global_sfx
        1: effect_sfx
        2: sample_stream
        3: effect_sfx_alias

  impact_event:
    seq:
      - id: timelines
        type: u1
        repeat: expr
        repeat-expr: 7
        doc: |
          Timeline numbers. Each target spawns the timeline at array index 0 if it is not
          an actor, otherwise at the array index given by the target's unk1. After the
          last target, the timeline at array index 6 is spawned once.
      - id: frame
        type: u1
      - id: delay
        type: u1
        doc: Frames between the spawns for successive targets.
      - id: unused
        size: 3
        doc: Never read by the game. Nonzero in a few events.

  render_event:
    seq:
      - id: frame
        type: b9
      - id: lifetime
        type: b9
      - id: renderer
        type: b3
      - id: definition
        type: b6
      - id: unk27
        type: b5
      - id: param
        type: u2
      - id: unused
        type: u2
        doc: Events are 8 bytes apart. Not read by the game. Nonzero in most events.

  vibration_event:
    seq:
      - id: frame
        type: b9
      - id: pattern
        type: b5
      - id: condition
        type: b2
        enum: condition
      - id: unused
        type: u2
        doc: Never read by the game. Nonzero in a few events.
    enums:
      condition:
        0: always
        1: source_is_player
        2: target_is_player
        3: any_target_is_player

  color_event:
    seq:
      - id: frame
        type: u2
      - id: duration
        type: u2
      - id: r_offset
        type: u1
      - id: g_offset
        type: u1
      - id: b_offset
        type: u1
      - id: mode
        type: u1
        enum: color_mode
    enums:
      color_mode:
        0: add
        1: half_add
        2: grayscale_tint
        3: dim_grayscale_tint
        4: add_from_base
        5: half_add_from_base
        6: grayscale_tint_from_base
        7: dim_grayscale_tint_from_base
        8: reset
        9: pulse_add_from_base
        11: cancel
        12: invert_add
        13: three_quarters_add_from_base
        15: reset_final


  raw_event:
    seq:
      - id: data
        type: u4

  actor_command_event:
    seq:
      - id: frame
        type: b9
      - id: command
        type: b7
        enum: command
      - id: arg0
        type: u1
        doc: |
          start_trail, set_locator_flag, reattach_locator, camera_look_at_locator: locator.
          set_weapon_glow: brightness, 0 off. play_actor_animation: animation, 4 and above
          pick a random one of 3. camera_reset: duration in frames.
      - id: arg1
        type: u1
        doc: |
          start_trail: two decimal digits. The ones digit is the trail color and the tens
          digit is the trail texture.
          camera_look_at_locator: duration in frames.
    enums:
      command:
        0: apply_target_effect
        1: apply_source_effect
        2: activate_map_tile
        3: start_trail
        4: stop_trails
        5: set_locator_flag
        6: pause_script
        7: freeze_cloudstone
        8: end_source_actor_loop
        9: reattach_locator
        10: set_weapon_glow
        11: play_actor_animation
        12: unlock_map_lock
        13: camera_look_at_locator
        14: camera_reset
        15: open_battle_ability_window

  camera_shake_event:
    seq:
      - id: frame
        type: b9
      - id: reserved0
        type: b7
        valid: 0
      - id: reserved1
        type: u2
        valid: 0
      - id: lateral
        type: b1
      - id: vertical
        type: b1
      - id: forward
        type: b1
      - id: roll
        type: b1
      - id: pattern
        type: b5
      - id: amplitude
        type: b7
      - id: frequency_is_curve
        type: b1
      - id: frequency
        type: b7
      - id: jitter_is_curve
        type: b1
      - id: jitter
        type: b7

  curves:
    seq:
      - id: num_curves
        type: u2
        valid:
          max: 32
      - id: data_offset
        type: u2
        valid:
          expr: _ == 4 + num_curves
      - id: sample_counts
        type: u1
        repeat: expr
        repeat-expr: num_curves.as<u2>
      - id: curves
        type: curve(sample_counts[_index])
        repeat: expr
        repeat-expr: num_curves.as<u2>
      - id: unused
        size-eos: true
        doc: Alignment tail - align4(align4(4 + num_curves) + sum(sample_counts)). Never read by the game.

  curve:
    params:
      - id: num_samples
        type: u4
    seq:
      - id: samples
        type: u1
        repeat: expr
        repeat-expr: num_samples

  effect_scripts:
    seq:
      - id: ops
        type: op
        repeat: until
        repeat-until: >-
          _.opcode == op::opcode::end and (_io.size - _io.pos < 3
          or (_io.size - _io.pos == 3 and _.next_byte != op::opcode::end.to_i))
        doc: |
          Accounts for E000 which has an additional used end op at the end of the data.
          A bit hacky, but it works for the original data set and it would be
          difficult to express in kaitai otherwise (if at all).
      - id: padding
        size-eos: true
        doc: |
          align4. Junk: equals the previous effect file's bytes at the same
          file offset.

  op:
    seq:
      - id: opcode
        type: u1
        enum: opcode
      - id: operands
        type:
          switch-on: opcode
          cases:
            'opcode::yield_jump': jump_target
            'opcode::jump': jump_target
            'opcode::spawn_child': jump_target
            'opcode::set_unused_global': unused_global_operand
            'opcode::start_renderer': start_renderer
            'opcode::jump_if_no_renderers': jump_target
            'opcode::load_timeline_and_restart': timeline_operand
            'opcode::jump_if_mode_zero': jump_target
            'opcode::set_var': set_var
            'opcode::jump_if_var_equals': jump_if_var_equals
            'opcode::jump_if_particle_count_equals': jump_if_particle_count_equals
            'opcode::spawn_particles': var_operand
            'opcode::load_timeline_from_var': var_operand
            'opcode::update_tracks': update_tracks
            'opcode::jump_if_tracks_done': jump_target
            'opcode::set_definition_colors': set_definition_colors
    instances:
      next_byte:
        pos: _io.pos
        type: u1
    enums:
      opcode:
        0x00: yield_jump
        0x01: jump
        0x02: spawn_child
        0x03: end
        0x04: set_unused_global
        0x05: start_renderer
        0x06: jump_if_no_renderers
        0x07: load_timeline_and_restart
        0x08: jump_if_mode_zero
        0x0b: update_renderers
        0x0c: update_locators
        0x0d: set_locator_y
        0x0e: init_locators
        0x0f: set_var3_from_mode
        0x10: set_var
        0x11: jump_if_var_equals
        0x16: jump_if_particle_count_equals
        0x20: spawn_particles
        0x21: update_particles
        0x22: set_physics
        0x23: signal_source_actor
        0x24: reset_mode
        0x28: nop
        0x29: load_timeline_from_var
        0x2a: update_tracks
        0x2b: jump_if_tracks_done
        0x2c: free_tracks
        0x2d: set_definition_colors
        0x2e: set_preset_colors_2
        0x2f: signal_parent_done
        0x30: set_preset_colors_5

  jump_target:
    seq:
      - id: target
        type: u2

  unused_global_operand:
    seq:
      - id: value
        type: u1
        valid: 0

  timeline_operand:
    seq:
      - id: timeline
        type: u1

  var_operand:
    seq:
      - id: var
        type: u1

  start_renderer:
    seq:
      - id: renderer
        type: u1
      - id: param
        type: u4

  set_var:
    seq:
      - id: var
        type: u1
      - id: value
        type: u2

  jump_if_var_equals:
    seq:
      - id: var
        type: u1
      - id: value
        type: u2
      - id: target
        type: u2

  jump_if_particle_count_equals:
    seq:
      - id: count
        type: u1
      - id: target
        type: u2

  update_tracks:
    seq:
      - id: child_entry
        type: u2

  set_definition_colors:
    seq:
      - id: definition
        type: b6
      - id: r_curve
        type: b6
      - id: g_curve
        type: b6
      - id: b_curve
        type: b6

  effect_definitions:
    seq:
      - id: num_definitions
        type: u4
      - id: definitions
        type: effect_definition
        repeat: expr
        repeat-expr: num_definitions
      - id: unused
        size-eos: true
        doc: |
          Never read by the game; 16 bytes in every file, nonzero in about half of them.

  effect_definition:
    seq:
      - id: texture_script
        type: u1
      - id: texture_animation
        type: u1
      - id: end_effect
        type: u1
        doc: 1-based index of the definition spawned at this particle's position when it expires. 0 is none.
      - id: tick_effect
        type: u1
        doc: 1-based index of the definition spawned from this particle every frame it lives. 0 is none.
      - id: anchor
        type: b3
        enum: anchor
      - id: shape
        type: b3
        enum: shape
      - id: target_space
        type: b3
        enum: target_space
      - id: unk9
        type: b2
      - id: distribution
        type: b2
        enum: distribution
      - id: velocity_mode
        type: b3
        enum: velocity_mode
      - id: streak
        type: b1
      - id: local_to_anchor
        type: b1
      - id: rotate_by_anchor
        type: b1
      - id: cull_below
        type: b1
        doc: Skips drawing particles whose y is positive (below the anchor plane).
      - id: reserved_flags
        type: b6
        valid: 0
      - id: style
        type: b6
      - id: center_curve
        type: u1
      - id: extent_curve
        type: u1
      - id: direction_curve
        type: u1
      - id: direction_spread_curve
        type: u1
      - id: speed_curve
        type: u1
      - id: force_curve
        type: u1
      - id: force_rate_curve
        type: u1
      - id: target_curve
        type: u1
      - id: target_spread_curve
        type: u1
      - id: homing_curve
        type: u1
      - id: mass_curve
        type: u1
      - id: gravity_curve
        type: u1
      - id: lifetime_curve
        type: u1
      - id: count_curve
        type: u1
      - id: interval_curve
        type: u1
      - id: radius_curve
        type: u1
      - id: center
        type: vector
      - id: extent
        type: vector
      - id: radius
        type: lerp
        doc: |
          Fixed point (4096 is 1). Fraction of extent that sampling stays outside of in
          volume mode.
      - id: direction
        type: vector
      - id: direction_spread
        type: vector
      - id: force_min
        type: vector
      - id: force_max
        type: vector
      - id: force_rate_min
        type: vector
      - id: force_rate_max
        type: vector
      - id: target
        type: vector
      - id: target_spread
        type: vector
      - id: mass
        type: range
      - id: gravity
        type: range
      - id: speed
        type: range
      - id: homing
        type: range
      - id: lifetime
        type: range
      - id: count
        type: lerp
      - id: interval
        type: lerp
      - id: r_curve
        type: u1
      - id: g_curve
        type: u1
      - id: b_curve
        type: u1
      - id: reserved
        type: u1
        valid: 0
      - id: anchor_locator
        type: u1
      - id: target_locator
        type: u1
      - id: polygon_sides
        type: u1
      - id: polygon_cycle
        type: u1
    enums:
      anchor:
        0: none
        1: global_position
        2: anchor_locator
        4: parent
      shape:
        0: sphere
        1: box
        2: cone
        3: cylinder
        4: disc
        5: square
        6: polygon
      target_space:
        0: absolute
        1: absolute_alt
        2: global_point
        3: target_locator
      distribution:
        0: volume
        1: surface
        2: corners
      velocity_mode:
        0: direction
        1: inward
        2: aim_point_a
        3: aim_point_b
        4: world
        
  effect_settings:
    seq:
      - id: gravity
        type: vector
      - id: drag
        type: lerp
      - id: definition_count
        type: u1
        doc: Matches num_definitions where that block exists. Never read by the game.
      - id: reserved
        type: u1
        valid: 0
      - id: gravity_curve
        type: u1
      - id: drag_curve
        type: u1
      - id: stage_count
        type: u1
      - id: locator_count
        type: u1
      - id: timeline_ids
        type: u1
        repeat: expr
        repeat-expr: '_io.size >= 26 ? 4 : 2'
      - id: unused
        size-eos: true
        doc: Never read by the game.

  effect_locators:
    seq:
      - id: locators
        type: locator
        repeat: eos

  locator:
    seq:
      - id: transform
        type: b1
      - id: attached
        type: b1
      - id: inherit_bone
        type: b1
      - id: anchor_source
        type: b2
        enum: actor_ref
      - id: follow_anchor
        type: b1
      - id: absolute_position
        type: b1
      - id: has_target
        type: b1
      - id: follow_target
        type: b1
      - id: inherit_target_bone
        type: b1
      - id: target_source
        type: b2
        enum: actor_ref
      - id: motion
        type: b2
        enum: motion_kind
      - id: orientation
        type: b2
        enum: orientation
      - id: anchor_actor
        type: u1
      - id: anchor_bone
        type: u1
      - id: translation_curve
        type: u1
      - id: motion_curve
        type: u1
        doc: Zero-based curve index, unlike the other curve ids where 0 is none.
      - id: rotation_curve
        type: u1
      - id: scale_curve
        type: u1
      - id: rotation_x
        type: s2
      - id: target_actor
        type: b5
      - id: ease
        type: b2
        enum: ease
      - id: reverse
        type: b1
      - id: target_bone
        type: b8
      - id: rotation_y
        type: s2
      - id: last_frame
        type: b8
      - id: control_radius
        type: b4
      - id: control_radius_jitter
        type: b4
      - id: rotation_z
        type: s2
      - id: control_angle
        type: b4
      - id: control_angle_jitter
        type: b4
      - id: control0_along
        type: b4
      - id: control1_along
        type: b4
      - id: rotation_rate
        type: vector
      - id: translation
        type: vector
      - id: scale
        type: vector
    enums:
      actor_ref:
        0: fixed
        1: source
        2: target
      motion_kind:
        0: none
        1: line
        2: spline
      orientation:
        0: none
        1: anchor_yaw
        2: look_at_anchor
        3: look_at_target
      ease:
        0: linear
        1: smooth
        2: curve

  vibration_patterns:
    seq:
      - id: num_patterns
        type: u4
      - id: offsets
        type: u2
        repeat: expr
        repeat-expr: num_patterns.as<u4>
      - id: unused
        size: (4 - _io.pos % 4) % 4
        doc: align4. Never read by the game. Nonzero in about half of the files.
      - id: patterns
        type: vibration_pattern
        repeat: expr
        repeat-expr: num_patterns.as<u4>

  vibration_pattern:
    seq:
      - id: large_motor_offset
        type: u1
      - id: small_motor
        type: keyframe
        repeat: until
        repeat-until: _.frames == 0
      - id: large_motor
        type: keyframe
        repeat: until
        repeat-until: _.frames == 0
      - id: unused
        size: (4 - _io.pos % 4) % 4
        doc: align4. Never read by the game. Nonzero in about half of the files.

  keyframe:
    seq:
      - id: frames
        type: u1
      - id: value
        type: u1

  sfx_bank:
    seq:
      - id: num_sfx
        type: u4
      - id: sfx_offsets
        type: u4
        repeat: expr
        repeat-expr: num_sfx.as<u4>
      - id: sfx
        type: >-
          akao_sfx(_index + 2 < num_sfx
          ? sfx_offsets[_index + 2] - sfx_offsets[_index + 1]
          : _io.size - sfx_offsets[_index + 1])
        repeat: expr
        repeat-expr: num_sfx.as<u4> - 1

  akao_sfx:
    params:
      - id: size
        type: u4
    seq:
      - id: magic
        contents: AKAO
      - id: id
        type: u2
      - id: length
        type: u2
        valid: 0
      - id: flags
        type: b15
      - id: multi_voice
        type: b1
      - id: timestamp
        contents: [0, 0, 0, 0, 0, 0]
      - id: data
        size: size - 16

  sample_stream:
    seq:
      - id: magic
        contents: AKAO
      - id: reserved0
        type: u4
        repeat: expr
        repeat-expr: 3
        valid: 0
      - id: data_size
        type: u4
      - id: loop_offset
        type: u4
      - id: stereo
        type: b1
      - id: loop
        type: b1
      - id: reserved_flags
        type: b30
        valid: 0
      - id: sample_rate
        type: u4
      - id: unknown
        type: u4
        doc: copied into CurrentPage but doesn't seem used.
      - id: reserved1
        type: u4
        repeat: expr
        repeat-expr: 7
        valid: 0
      - id: data
        size-eos: true

  lerp:
    seq:
      - id: start
        type: s2
      - id: end
        type: s2

  vector:
    seq:
      - id: x
        type: lerp
      - id: y
        type: lerp
      - id: z
        type: lerp

  range:
    seq:
      - id: min
        type: lerp
      - id: max
        type: lerp
