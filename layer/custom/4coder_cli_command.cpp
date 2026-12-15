struct Cli_Command{
    String8 output_buffer;
    String8 command;
    String8 directory;
};

global Cli_Command previous_cli;

function b32
run_cli_command(Application_Links *app, Cli_Command cli){
    // NOTE(nasr): view 0 -> output still goes to the buffer, but no view is switched to it.
    if (!exec_system_command(app, 0, buffer_identifier(cli.output_buffer), cli.directory, cli.command,
                             CLI_OverlapWithConflict|CLI_CursorAtEnd|CLI_SendEndSignal)){
        return false;
    }
    lock_jump_buffer(app, cli.output_buffer);
    return true;
}

CUSTOM_COMMAND_SIG(execute_previous_cli)
CUSTOM_DOC("Repeat the last shell command in its original directory and output buffer."){
    if (previous_cli.command.size){ run_cli_command(app, previous_cli); }
}

function void
query_cli_command(Application_Links *app, b32 choose_output_buffer){
    Scratch_Block scratch(app);
    Query_Bar_Group group(app);
    Cli_Command cli = {};
    cli.output_buffer = str8_lit("*compilation*");

    u8 output_space[1024];
    Query_Bar output = {};
    if (choose_output_buffer){
        output.prompt = str8_lit("Output Buffer: ");
        output.string = SCu8(output_space, (u64)0);
        output.string_capacity = sizeof(output_space);
        if (!query_user_string(app, &output) || !output.string.size){ return; }
        cli.output_buffer = output.string;
    }

    u8 command_space[1024];
    Query_Bar command = {};
    command.prompt = str8_lit("Command: ");
    command.string = SCu8(command_space, (u64)0);
    command.string_capacity = sizeof(command_space);
    if (!query_user_string(app, &command) || !command.string.size){ return; }
    cli.command = command.string;
    cli.directory = push_hot_directory(app, scratch);
    if (!cli.directory.size || !run_cli_command(app, cli)){ return; }

    local_persist Arena history = {};
    if (!history.base_allocator){ history = make_arena_system(); }
    linalloc_clear(&history);
    previous_cli.output_buffer = push_string_copy(&history, cli.output_buffer);
    previous_cli.command = push_string_copy(&history, cli.command);
    previous_cli.directory = push_string_copy(&history, cli.directory);
}

CUSTOM_COMMAND_SIG(execute_any_cli)
CUSTOM_DOC("Run a shell command in the current directory and send its output to *compilation*."){
    query_cli_command(app, false);
}

CUSTOM_COMMAND_SIG(execute_cli_with_output_buffer)
CUSTOM_DOC("Choose an output buffer, then run a shell command in the current directory."){
    query_cli_command(app, true);
}
