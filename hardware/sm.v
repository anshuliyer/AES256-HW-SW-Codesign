module state_machine(input wire [7:0]in, input wire clk, output wire l);
assign l=~^in;
endmodule

