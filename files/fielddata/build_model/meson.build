prebuilt_files = [
    'bm_field.narc',
    'bm_room.narc',
    'bm_field_matshp.dat',
    'bm_room_matshp.dat',
]

foreach f : prebuilt_files
    nitrofs_files += fs.copyfile(f)
endforeach

subdir('build_model')

build_model_narc = custom_target('build_model.narc',
    output: [
        'build_model.narc',
        'build_model.naix'
    ],
    input: [
        build_model_nsbmd
    ],
    command: [
        nitroarc_exe,
        '--create',
        '--index-namespace',
        '--files-from', files('build_model.order'),
        '--file', '@OUTPUT0@',
        '@PRIVATE_DIR@',
    ],
)

nitrofs_files += build_model_narc
naix_headers += build_model_narc[1]
