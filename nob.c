#define NOB_IMPLEMENTATION
#include "nob.h"

#define BUILD_FOLDER "build/"
#define SRC_FOLDER "src/"

void append_flags(Nob_Cmd *cmd) {
  nob_cmd_append(cmd, "-Wall");
  nob_cmd_append(cmd, "-Wextra");
  nob_cmd_append(cmd, "-lraylib");
  nob_cmd_append(cmd, "-lm");
  nob_cmd_append(cmd, "-ldl");
  nob_cmd_append(cmd, "-lrt");
}

int main(int argc, char **argv) {
  NOB_GO_REBUILD_URSELF(argc, argv);

  const char *program = nob_shift_args(&argc, &argv);
  (void)program;

  if (!nob_mkdir_if_not_exists(BUILD_FOLDER))
    return 1;

  Nob_Cmd cmd = {0};
  nob_cmd_append(&cmd, "cc");
  append_flags(&cmd);
  nob_cmd_append(&cmd, "-o", BUILD_FOLDER "main", SRC_FOLDER "main.c");

  if (!nob_cmd_run(&cmd))
    return 1;

  if (argc > 0) {
    const char *subcmd = nob_shift_args(&argc, &argv);

    if (strcmp(subcmd, "run") == 0) {
      cmd.count = 0;
      nob_cmd_append(&cmd, BUILD_FOLDER "/main");

      nob_da_append_many(&cmd, argv, argc);

      if (!nob_cmd_run(&cmd))
        return 1;
    } else {
      nob_log(NOB_ERROR, "Unknown subcommand: %s", subcmd);
      return 1;
    }
  }

  return 0;
}
