#!/usr/bin/env ruby

require 'fileutils'

if ARGV.empty?
	puts "Usage: ruby archive.rb <directory_name>"
	exit 1
end

new_dir_name = ARGV[0]
archive_dir = ".archive/#{new_dir_name}"

FileUtils.mkdir_p(archive_dir)

directories_to_copy = ["source", "include"]
file_to_copy = "CMakeLists.txt"

directories_to_copy.each do |dir|
	if Dir.exist?(dir)
		FileUtils.cp_r(dir, archive_dir)
		puts "Copied directory: #{dir} to #{archive_dir}"
	else
		puts "Directory not found: #{dir}"
	end
end

# Copy the file
if File.exist?(file_to_copy)
	FileUtils.cp(file_to_copy, archive_dir)
	puts "Copied file: #{file_to_copy} to #{archive_dir}"
else
	puts "File not found: #{file_to_copy}"
end
