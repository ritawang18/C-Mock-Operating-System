//
// Created by Rita王译萱 on 4/16/25.
// This is the file that holds all the enum values for studio 16-21 and lab5
//

#ifndef ENUM_H
#define ENUM_H

#pragma once

enum success {
    success=0,
};
enum file_system {
    null_file_pointer=3,
    file_already_exist_in_system=4,
};

enum Image_File {
    invalid_character = 21,
    invalid_size = 22,
    operation_not_supported = 23,
};

enum Video_File {
    invalid_input = 31,
};

enum Command_Prompt{
    quit=-7,
    command_exist=-3,
    file_notin_system=7,
    file_is_open=8,
    file_wasnot_open=6,
};
enum Touch_Command{
    file_addtosystem_failed=-77,
    file_creation_failed=-66,
    this_command_not_exist = -55,
};

enum Simple_File_Factory {
    expected_name_length=4,
};

enum Display_Command {
    invalid_display = 301,
    command_does_not_exist = 302,
};

enum LS_Command {
    Invalid_ls_command=100,
    line_width=21,
};

enum Removed_Command {
    specify_file_removed=101,
    deletion_failed=102,
};


enum Cat_Command {
    command_not_exist = 293,
    file_doesnot_exist=294,
};

enum Copy_command {
    no_copy_file_name=103,
    file_extension_not_valid=104,
    copy_not_created=105,
    file_not_found=106,
};

enum macro_command {
    parse_error=107,
    combined_command_num=3,
};

#endif //ENUM_H
