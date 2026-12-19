#pragma once

#include <sys/types.h>

/*
 * From https://www.nongnu.org/ext2-doc/ext2.html#superblock
*/
struct ext2_superblock {
    u32 s_inodes_count;
    u32 s_blocks_count;
    u32 s_r_block_count;
    u32 s_free_block_count;
    u32 s_free_inodes_count;
    u32 s_first_data_block;
    u32 s_log_block_size;
    u32 s_log_frag_size;
    u32 s_blocks_per_group;
    u32 s_frags_per_group;
    u32 s_inodes_per_group;
    u32 s_mtime;
    u32 s_wtime;

    u16 s_mnt_count;
    u16 s_max_mnt_count;
    u16 s_magic; // Magic bytes
    u16 s_state;
    u16 s_errors;
    u16 s_minor_rev_level;

    u32 s_lastcheck;
    u32 s_checkinterval;
    u32 s_creator_os;
    u32 s_rev_level;

    u16 s_def_resuid;
    u16 s_def_resgid;

    // EXT2_DYNAMIC_REV Specific
    u32 s_first_ino;
    u16 s_inode_size;
    u16 s_block_group_nr;
    u32 s_feature_compat;
    u32 s_feature_incompat;
    u32 s_feature_ro_compat;
    u128 s_uuid;
    char s_volume_name[16];
    char s_last_mounted[64];
    u32  s_algo_bitmap;

    // Performance Hints
    u8  s_prealloc_blocks;
    u8  s_prealloc_dir_blocks;
    u16 ALIGNMENT_reserved;

    // Journaling Support
    u128 s_journal_uuid;
    u32 s_journal_inum;
    u32 s_journal_dev;
    u32 s_last_orphan;

    // Directory Indexing Support
    u32 s_hash_seed[4];
    u8  s_def_hash_version;
    char PADDING_reserved[3];

    // Other options
    u32 s_default_mount_options;
    u32 s_first_meta_bg;

    // Rest unused...
} __attribute__((packed));