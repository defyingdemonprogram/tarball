#define NOB_IMPLEMENTATION
#include "nob.h"

#define BUILD_DIR "build/"

bool delete_walk_entry(Walk_Entry entry) {
    return delete_file(entry.path);
}

bool delete_dir_recursively(const char *dir_path) {
    return walk_dir(dir_path, delete_walk_entry, .post_order = true);
}

bool build_exec(Cmd *cmd, Procs *procs, char *source_path, char *bin_path) {
    cmd_append(cmd, "clang");
    cmd_append(cmd, "-Wall", "-Wextra", "-ggdb", "-fsanitize=memory");
    cmd_append(cmd, "-o", bin_path);
    cmd_append(cmd, source_path);
    if (!cmd_run(cmd, .async=procs)) return false;
    return true;
}

bool test_packer(Cmd *cmd) {
    cmd_append(cmd, BUILD_DIR"packer");
    cmd_append(cmd, BUILD_DIR"test.tar");
    return cmd_run(cmd);
}

bool test_unpacker(Cmd *cmd) {
    if (!delete_dir_recursively(BUILD_DIR"unpacked/")) return 1;
    if (!mkdir_if_not_exists(BUILD_DIR"unpacked/")) return 1;

    cmd_append(cmd, BUILD_DIR"unpacker");
    cmd_append(cmd, BUILD_DIR"adata.tar");
    cmd_append(cmd, BUILD_DIR"unpacked/");
    if (!cmd_run(cmd)) return false;

    cmd_append(cmd, "diff");
    cmd_append(cmd, "-u");
    cmd_append(cmd, "-r");
    cmd_append(cmd, "./data/");
    cmd_append(cmd, BUILD_DIR"unpacked/data/");

    if (!cmd_run(cmd)) return false;
    return true;

}

int main(int argc, char **argv) {
    GO_REBUILD_URSELF(argc, argv);

    Cmd cmd = {0};
    Procs procs = {0};

    if (!mkdir_if_not_exists(BUILD_DIR)) return 1;

    cmd_append(&cmd, "tar");
    cmd_append(&cmd, "--create");
    cmd_append(&cmd, "--file");
    cmd_append(&cmd, BUILD_DIR"adata.tar");
    cmd_append(&cmd, "./data");
    if (!cmd_run(&cmd, .async=&procs)) return 1;

    if (!build_exec(&cmd, &procs, "unpacker.c", BUILD_DIR"unpacker")) return 1;
    if (!build_exec(&cmd, &procs, "packer.c", BUILD_DIR"packer")) return 1;

    procs_flush(&procs);
   
    test_unpacker(&cmd);
    test_packer(&cmd);
    // cmd_append(&cmd, "/home/sanjeev/Desktop/Trainee/program_p/c/gf/gf2");
    return 0;
}

