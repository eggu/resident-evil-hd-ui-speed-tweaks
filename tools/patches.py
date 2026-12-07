"""Instruction guards for the supported Steam bhd.exe (2026 build). UI timers count 30 Hz frames."""
# "Loading..." / "Saving..." minimum display: mov [reg+off], 60.0 (2 s). Immediate is the last 4 bytes.
WAITS = [
    (0x52e45c, 'c7868002000000007042'),  # load screen: loading
    (0x52e6be, 'c7868002000000007042'),  # load screen: loading the selected file
    (0x52e8fb, 'c7878002000000007042'),  # save screen: reading the slot list
    (0x52eb58, 'c7878002000000007042'),  # save screen: saving the slot
    (0x53001b, 'c7463c00007042'),        # uSystemSave: saving system data
    (0x4670dd, 'c786e400000000007042'),  # title boot flow (0x467090): loading saved data
    (0x467273, 'c786e400000000007042'),  # title boot flow: saving
    (0x4675e4, 'c786e400000000007042'),  # title boot flow: saving
]
# Success notices: "Load successful." frames and the hold before it closes; "Save successful." frames.
NOTICES = [
    (0x52e772, 'c7042400007042'),
    (0x52e799, 'c7868002000000007042'),
    (0x53011d, 'c7042400007042'),
    (0x467709, 'c7042400007042'),  # title boot flow: "Load successful." (0x469320, then waits until closed)
    (0x46773c, 'c7042400007042'),  # title boot flow: "Save successful."
]
# Shared screen fade setter (uBhdPrimUI_Fade, all 306 fade calls): movss xmm2, [esp+4] (duration).
FADES = [(0x5412e0, 'f30f10542404')]
# Typewriter: cDoor message 57 (ink ribbon) / 58 (no ribbon) via 0x4f64e0, and its text lookup 0x4763c0.
TYPEWRITER_CALLS = [(0x46b5f6, 'e8e5ae0800'), (0x46b612, 'e8c9ae0800')]
TYPEWRITER_TEXTS = [(0x4f650c, 'e8affef7ff')]
# Data-access icon notice in the boot flow 0x467a60: call 0x51d130 (OK clicked?) while the notice is ready.
AUTO_CONFIRMS = [(0x467c7d, 'e8ae540b00')]
# Boot: aLogo picks its first state from table 0xcb6328 by +0xa8 (0 logos, 1 opening movie, 2 go to aInit).
SKIP_INTROS = [(0x4665f2, '8b86a8000000')]  # mov eax,[esi+0xa8] -> mov eax,2
# Title "press any key" (title GUI state 2): call 0x532c90 checks keys and sets state 3 when pressed.
PRESS_STARTS = [(0x532ee5, 'e8a6fdffff')]
# Title GUI state 1 waits for its intro animation (+0x244 == 0x15): jne 0x53301e -> nops.
PRESS_START_ANIMS = [(0x532ec4, '0f8554010000')]
GROUPS = [('WAIT', WAITS), ('NOTICE', NOTICES), ('FADE', FADES),
          ('TYPEWRITER_CALL', TYPEWRITER_CALLS), ('TYPEWRITER_TEXT', TYPEWRITER_TEXTS), ('AUTO_CONFIRM', AUTO_CONFIRMS),
          ('SKIP_INTRO', SKIP_INTROS), ('PRESS_START', PRESS_STARTS),
          ('PRESS_START_ANIM', PRESS_START_ANIMS)]
PATCHES = [(at, bytes.fromhex(before), kind) for kind, rows in GROUPS for at, before in rows]


def header():
    rows = ['{0x%x,{%s},%d,%s}' % (at, ','.join(str(x) for x in before), len(before), kind)
            for at, before, kind in PATCHES]
    return ('enum patch_kind { %s };\n' % ', '.join(kind for kind, _ in GROUPS) +
            'struct patch { DWORD at; BYTE before[10]; SIZE_T size; enum patch_kind kind; };\n'
            'static const struct patch patches[]={' + ','.join(rows) + '};\n'
            'enum { PATCH_COUNT=sizeof(patches)/sizeof(patches[0]) };\n')
