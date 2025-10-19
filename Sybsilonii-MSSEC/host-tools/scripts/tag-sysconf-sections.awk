BEGIN {
	section_keys["system"] = 1
	section_keys["general"] = 2
	section_keys["common"] = 3
	section_keys["subsystem"] = 4
	section_keys["bus"] = 5
	section_keys["device"] = 6
	section = "general"
	sort_key = section_keys[section]
}

$0 ~ /^( |\t)*#.*$/ \
{
	next
}

$0 ~ /^( |\t)*$/ \
{
	next
}

$0 ~ /^( |\t)*section( |\t)*.*$/ \
{
	section=$2
	if ( section_keys[section] != "" )
		sort_key = section_keys[section]
	print sort_key " " $0
	next
}

{
	print sort_key " " toupper(section) " " $0
}
