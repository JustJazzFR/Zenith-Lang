# The core language design...
This language is made to be a low level systems language made to bridge the gap between low level and high level w/ zero overhead. Compiled w/ llvm
Its an OOP language that operates a little differently than a traditional OOP language (only uses structs with linked functions and other things to achieve OOP features).

# Basic hello world idea:
\+ std:logging:write; // import

linked fnt main() // makes the main fucntion discovered by the linker
    write("Hello world!\n");
end //i like the text based end cause it looks cleaner imo

for formatting
"?{variable}" // standard debug formatting. works for most stuff
"i{variable}" // integral number format
"f{variable}" // floating point number format, also has f.2 for decimal places
"0x{variable}" // hexadecimal representation
"0{variable}" // binary representation
"@{variable/ptr}" // address of the variable
"*{ptr}" // value of pointer, no deref needed cause auto deref until value reached
"#{}" // custom formatting (for structs and what not)
# variables:
name\<type> = value;
// or inferred
name\<?> = value;

basic types include:
- int
- long
- short
- llong // 128 bit int
- byte //same as char
- double
- float
	+ all of these can be prefixed with u to make them unsigned
- bool
- os_size // like size_t or usize

# basic vector impl to show how memory works (used rust syntax highlights for now):
```rust
pub Vector<T> :: linkable struct  // :: is variable contiguous assignment operator. usd for enums, unions, structs, and tuples
		priv items<T*[]>,
		priv size<os_size>,
end

pub linked fnt Vector<T>:new(data<T[]>) ~> self
		self:items => |data.len|; // allocate len items on heap
		self:items = data; // data is promoted to heap
		self:size = data.len;
		// implicit return on the struct instance at the end of this scope
end

pub linked deferred fnt Vector<T>:free() // deffered functions run at end of struct lifetime and struct is cleaned at the end of that scope it dies in IF AND ONLY IF LINKED TO A STRUCT, else they run at the end of scope.
// lifetimes are determined at the last mention of an obj if not local function variable/args (that arent on heap) and at the last scope of it's mention it is cleaned.
// works with raw pointers tht arent pointing to heap and ofc refrences as 'safe pointer' (so no pointer arithmetic cause refrences need to always point to valid memory)
	 clear self:items; // clear frees memory and sets to nil (pointer address of 0)
end

pub linked fnt Vector<T>:push(item<T>)
		self:items => |self:size + 1|; //reallocation and point the pointer to the new memory. preserves the data
		++self:size;
		self:items[self:size - 1] = item; // item also promoted to heap here too
end

pub linked fnt Vector<T>:pop() ~> T*
		last<T*> => self:items[self:size - 1];
		--self:size;
		self:items => |self:size|; // frees previous memory and now points to smaller memory. kicks whatever memory doesnt fit in the smaller block
		ret last;
end

pub linked fnt Vector<T>:len() ~> os_size
		ret self:size;
end

pub linked fnt Vector<T>:empty() ~> bool
		ret self:size == 0;
end

$formatter
pub linked fnt Vector<T>:fmt() |req T:$formatter fmt()| ~> byte[] emit std:fmt:Err //requires T to contain a fmt fucntion w/ formatter modifier, this is a function contract.
		formatted<byte[]> = std:fmt:concat("Items: [", for self:items:$formatter fmt() catch !!, "]"); // call fmt on all the items, concats the strings together, and will only catch if single err is emited. !! returns to caller if error is emitted
		formatted += "\nSize: " + std:fmt:to_string(self:size) + "\n";
    ret formatted emit !!;
end

//usage
linked fnt main()
		list<Vector<int>> = :new({1, 2, 3}); // short initialization
		list:push(4);
		list:push(5);
		std:logging:write("List: #{list}\n");
		std:logging:write("Size: ?{list.len()}\n");

		std:logging:write("Last: ?{list.pop()}\n");
		std:logging:write("Size: ?{list.len()}\n");
end
```

also thought of adding modifiers ($modifier) like rust attributes which can modify and read code at compile time, also chainable. i like tht idea :)
