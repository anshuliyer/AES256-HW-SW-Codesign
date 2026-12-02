module adder(input wire a, input wire b, input wire c, output wire out, output wire c_out)
assign out=a^b^c;
assign c_out=(a&b)|(b&c)|(c&a);
endmodule
